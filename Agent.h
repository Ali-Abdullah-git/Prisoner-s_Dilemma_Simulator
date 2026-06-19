#pragma once

#include "raylib.h"
#include "HardMajority.h"
#include "SoftMajority.h"
#include "TitForTwoTats.h"
#include "TitForTat.h"
#include "Grudger.h"
#include "Pavlov.h"
#include "AlwaysCooperate.h"
#include "AlwaysDefect.h"
#include "Random.h"

#include<fstream>

#define MATCH_ROUNDS 100
#define COOLDOWN_DECREAMENT_PER_TICK 1.0f

class Agent {

private:
	static const char* HistoryFile;
	Strategy* strategy; //health of an agent is points of its strategy
	Vector2 position;
	Vector2 velocity;
	int radius;
	Color color;
	float cooldown;

public:
	Agent(Strategy* strat, float x_coor = 0, float y_coor = 0, float vel_x = 1, float vel_y = 1, int rad = 1, Color _color = RED);
	Strategy* getStrategy() const;

	float getCooldown() const;
	void decreaseCooldown();
	float getHealth() const;
	void setHealth(float);

	void move(float leftLim, float rightLim, float topLim, float bottomLim);
	void draw() const;

	bool overlap(const Agent* other) const;
	void executeMatch(Agent* other);

	Agent* child() const;
	void setToPosVelocity();
};