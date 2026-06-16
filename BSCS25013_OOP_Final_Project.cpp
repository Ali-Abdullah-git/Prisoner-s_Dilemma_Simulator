#include<iostream>
#include"Game.h"

#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 950

using namespace std;

int main() {
	Game game(250, WINDOW_WIDTH , 150, WINDOW_HEIGHT , 30, 2.5);

	InitWindow(WINDOW_WIDTH,WINDOW_HEIGHT,"PRISONERS DILEMMA SIMULATOR");
	SetTargetFPS(60);
	Color colors[] = { RED, GREEN, BLUE, MAGENTA, YELLOW, PINK, SKYBLUE, BEIGE, ORANGE };
	String strats[] = { "HardMajority", "SoftMajority", "TitForTwoTats", "Grudger","Pavlov","TitForTat","Random","AlwaysDefect","AlwaysCooperate" };
	String text;

	while (!WindowShouldClose()) {
		//update
		game.update();

		//draw
		BeginDrawing();
		ClearBackground(BLACK);
		

		DrawRectangle(0, 0, WINDOW_WIDTH, 150, BROWN);
		DrawText("Prisoner's Dilemma Simulator", 100, 50, 50, GOLD);
		DrawRectangle(0, 150, 250, WINDOW_HEIGHT, LIME);
		DrawText("Population", 5, 250, 30, BLACK);
		for (int i = 0; i < 9; i++) {
			text = strats[i] + " : " + game.getCount(strats[i]);
			DrawText(text.c_str(), 5, 300 + i * 60, 20, colors[i]);
		}

		DrawRectangle(250,150,WINDOW_WIDTH, WINDOW_HEIGHT,RED);
		DrawRectangle(255,155,WINDOW_WIDTH - 210, WINDOW_HEIGHT - 160 ,LIGHTGRAY);

		game.draw();
		EndDrawing();
	}
	CloseWindow();
	

	return 0;
}
