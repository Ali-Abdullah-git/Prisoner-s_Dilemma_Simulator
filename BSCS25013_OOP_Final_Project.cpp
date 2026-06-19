#include<iostream>
#include"Game.h"

#define WINDOW_WIDTH 1000.0f
#define WINDOW_HEIGHT 950.0f
#define SIDE_WINDOW_WIDTH 250.0f
#define BORDER_WIDTH 5.0f
#define TOP_WINDOW_HEIGHT 150.0f
#define GAME_WINDOW_WIDTH WINDOW_WIDTH - SIDE_WINDOW_WIDTH
#define GAME_WINDOW_HEIGHT WINDOW_HEIGHT - TOP_WINDOW_HEIGHT
#define FPS 60

using namespace std;

int main() {
	Game game(SIDE_WINDOW_WIDTH, TOP_WINDOW_HEIGHT , WINDOW_WIDTH, WINDOW_HEIGHT , 30, 5);

	InitWindow(WINDOW_WIDTH,WINDOW_HEIGHT,"PRISONERS DILEMMA SIMULATOR");
	SetTargetFPS(FPS);
	Color colors[] = { RED, GREEN, BLUE, MAGENTA, YELLOW, PINK, SKYBLUE, BEIGE, ORANGE };
	String strats[] = { "HardMajority", "SoftMajority", "TitForTwoTats", "Grudger","Pavlov","TitForTat","Random","AlwaysDefect","AlwaysCooperate" };
	String text;

	while (!WindowShouldClose()) {
		if (game.isEquilibriumReached()) {
			BeginDrawing();
			game.displayResults();
			EndDrawing();
			continue;
		}

		//update
		game.update();

		//draw
		BeginDrawing();
		ClearBackground(BLACK);
		

		DrawRectangle(0, 0, WINDOW_WIDTH, TOP_WINDOW_HEIGHT, BROWN);
		DrawText("Prisoner's Dilemma Simulator", 100, 50, 50, GOLD);
		DrawRectangle(0, 150, SIDE_WINDOW_WIDTH, WINDOW_HEIGHT, LIME);
		DrawText("Population", 25, 200, 30, BLACK);
		for (int i = 0; i < 9; i++) {
			text = strats[i] + " : " + game.getCount(strats[i]);
			DrawText(text.c_str(), 5, 300 + i * 60, 20, colors[i]);
		}

		DrawRectangle(SIDE_WINDOW_WIDTH, TOP_WINDOW_HEIGHT,WINDOW_WIDTH - SIDE_WINDOW_WIDTH, WINDOW_HEIGHT - TOP_WINDOW_HEIGHT, RED);
		DrawRectangle(SIDE_WINDOW_WIDTH + BORDER_WIDTH , TOP_WINDOW_HEIGHT + BORDER_WIDTH, WINDOW_WIDTH - SIDE_WINDOW_WIDTH - 2 * BORDER_WIDTH, WINDOW_HEIGHT - TOP_WINDOW_HEIGHT - 2 * BORDER_WIDTH ,LIGHTGRAY);

		game.draw();
		EndDrawing();
	}
	while(true)
		game.displayResults();

	CloseWindow();
	

	return 0;
}
