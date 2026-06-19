#pragma once
#include "Vector.h"
#include "Agent.h"
#include "raylib.h"
#include "AlwaysCooperate.h"
#include "AlwaysDefect.h"
#include "Random.h"
#include "TitForTat.h"
#include "Pavlov.h"
#include "Grudger.h"
#include "SoftMajority.h"
#include "HardMajority.h"
#include "TitForTwoTats.h"

#define DAMAGE_PER_TICK 0.5f
#define MAX_HEALTH 300.0f
#define DEFAULT_HEALTH 100.0f
#define MAX_POPULATION 100
#define SPEED_MULTIPLIER 10
#define MAX_EQUILIBRIUM_TICKS 300

class Game
{
private:

	Vector<Agent*> agents;
	Vector4 dimensions;
	int agent_radius;
	float agent_speed;

	bool equilibiumReached;
	int popLastTick;
	int equilibriumTickCounter;

	void InitializeAgents();

public:
	Game(float x_begin, float y_begin, float x_end, float y_end, int ag_rad, float ag_speed);
	~Game();
	void update();
	void draw() const;
	int getCount(String strat) const;
	bool isEquilibriumReached() const;
	void displayResults() const;
};

