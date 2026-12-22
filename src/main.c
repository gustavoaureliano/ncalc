#include <raylib.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb/stb_truetype.h>

enum {
	WIDTH = 160,
	HEIGHT = 64,
	SCALE = 4
};

// maybe change the raylib dependency here?
static Color pixels[HEIGHT][WIDTH];

static unsigned char *read_font_file(const char *path);

int main(int argc, char *argv[]) {
	(void)argc;
	(void)argv;
	InitWindow(WIDTH * SCALE, HEIGHT * SCALE, "NCalc Display");
	SetTargetFPS(1); // do i need to ?
	const Color backgroud_color = {
		.a = 255,
		.r = 9,
		.g = 51,
		.b = 42
	};
	int current_x = 64;
	int current_y = 32;
	const Color text_color = WHITE;
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			pixels[y][x] = backgroud_color;
		}
	}
	for (int x = 0; x < 32; x++) {
		pixels[current_y][x + current_x] = text_color;
	}

	// think about how to use fonts better later
	unsigned char *font_bytes = read_font_file("/usr/share/fonts/liberation/LiberationMono-Regular.ttf");
	if (font_bytes == NULL) {
		fprintf(stderr, "Could not read DejaVuSansMono.ttf");
		return 1;
	}
	stbtt_fontinfo font_info;
	int offset = stbtt_GetFontOffsetForIndex(font_bytes, 0);
	if (offset < 0) {
		fprintf(stderr, "Could not get font offset for given index\n");
		free(font_bytes);
		return 1;
	}
	if (!stbtt_InitFont(&font_info, font_bytes, offset)) {
		fprintf(stderr, "Could not initialize the font\n");
		free(font_bytes);
		return 1;
	}
	float scale = stbtt_ScaleForPixelHeight(&font_info, 20.0f);
	int width = 0;
	int heigth = 0;
	int x_offset = 0;
	int y_offset = 0;
	char *nums = "567";
	unsigned char *bitmap = stbtt_GetCodepointBitmap(
			&font_info,
			scale,
			scale,
			'6',
			&width,
			&heigth,
			&x_offset,
			&y_offset
			);
	(void)bitmap;
	for (int y = 0; y < heigth; y++) {
		for (int x = 0; x < width; x++) {
			Color color = {
				.a = 255,
				.r = bitmap[y*width + x],
				.g = bitmap[y*width + x],
				.b = bitmap[y*width + x]
			};
			pixels[y + HEIGHT/2 - heigth/2][x + WIDTH/4 - width/2] = color;
			if (bitmap[y*width + x] >= 128) {
				pixels[y + HEIGHT/2 - heigth/2][x + WIDTH - WIDTH/4 - width/2] = text_color;
			}
			// 	pixels[32][x] = text_color;
		}
	}
	stbtt_FreeBitmap(bitmap, font_info.userdata);
	for (size_t i = 0; i < strlen(nums); i++) {
		unsigned char *num_bitmap = stbtt_GetCodepointBitmap(
				&font_info,
				scale,
				scale,
				nums[i],
				&width,
				&heigth,
				&x_offset,
				&y_offset
				);
		(void)num_bitmap;
		for (int y = 0; y < heigth; y++) {
			for (int x = 0; x < width; x++) {
				if (num_bitmap[y*width + x] >= 128) {
					pixels[current_y + y_offset + y - 1][current_x + x_offset + x] = text_color;
				}
			}
		}
		current_x += width + x_offset;
		stbtt_FreeBitmap(num_bitmap, font_info.userdata);
	}

	Image image = {
		.data = pixels,
		.width = WIDTH,
		.height = HEIGHT,
		.mipmaps = 1,
		.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
	};
	Texture2D texture = LoadTextureFromImage(image); // loads into VRAM?
	SetTextureFilter(texture, TEXTURE_FILTER_POINT);
	// UnloadImage(image); // unload from ram?
	while (!WindowShouldClose()) {
		BeginDrawing();
		DrawTextureEx(texture, (Vector2){0, 0}, 0.0f, SCALE, WHITE);
		EndDrawing();
	}
	free(font_bytes);
	UnloadTexture(texture);
	CloseWindow();
	return 0;
}

static unsigned char *read_font_file(const char *path) {
	FILE *file = fopen(path, "rb");
	if (file == NULL) {
		return NULL;
	}
	if (fseek(file, 0, SEEK_END) != 0) {
		fclose(file);
		return NULL;
	}
	long size = ftell(file);
	if (size <= 0) {
		fclose(file);
		return NULL;
	}
	if (fseek(file, 0, SEEK_SET) != 0) {
		fclose(file);
		return NULL;
	}
	unsigned char *bytes = malloc((size_t)size);
	if (bytes == NULL) {
		fclose(file);
		return NULL;
	}
	size_t bytes_read = fread(bytes, 1, (size_t)size, file);
	fclose(file);
	if (bytes_read != (size_t)size) {
		free(bytes);
		return NULL;
	}
	return bytes;
}
