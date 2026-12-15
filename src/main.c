#include <raylib.h>

int main(int argc, char *argv[]) {
	(void)argc;
	(void)argv;
	const int screenWidth = 800;
	const int screenHeight = 450;
	InitWindow(screenWidth, screenHeight, "Basic window");
	SetTargetFPS(1); // do i need to ?
	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(DARKGREEN);
		DrawText("My text", 400, 200, 16, WHITE);
		EndDrawing();
	}
	CloseWindow();
	return 0;
}
