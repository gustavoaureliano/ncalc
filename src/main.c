#include <raylib.h>

int main(int argc, char *argv[]) {
	(void)argc;
	(void)argv;
	const int screenWidth = 800;
	const int screenHeight = 450;
	InitWindow(screenWidth, screenHeight, "Basic window");
	SetTargetFPS(1); // do i need to ?
	Image testimg = LoadImage("resources/testimg.bmp");
	ImageResize(&testimg, 320, 128);
	ImageFlipHorizontal(&testimg);;
	Texture2D texture = LoadTextureFromImage(testimg); // loads into VRAM?
	UnloadImage(testimg); // unload from ram?
	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(DARKGREEN);
		DrawTexture(texture, screenWidth/2 - texture.width/2, screenHeight/2 - texture.height/2, WHITE);
		DrawText("My text", 400, 200, 16, WHITE);
		EndDrawing();
	}
	UnloadTexture(texture);
	CloseWindow();
	return 0;
}
