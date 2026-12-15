#include <raylib.h>

enum {
	WIDTH = 160,
	HEIGHT = 64,
	SCALE = 4
};

// maybe change the raylib dependency here?
static Color pixels[HEIGHT][WIDTH];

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
	const Color text_color = WHITE;
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			pixels[y][x] = backgroud_color;
		}
	}
	for (int x = 64; x < 96; x++) {
		pixels[32][x] = text_color;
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
	UnloadTexture(texture);
	CloseWindow();
	return 0;
}
