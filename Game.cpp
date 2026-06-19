#include "Game.h"

Game::Game(float x_begin, float y_begin, float x_end, float y_end, int ag_rad, float ag_speed) :
    dimensions({ x_begin, y_begin, x_end, y_end }), agent_radius{ ag_rad }, agent_speed{ ag_speed }, equilibiumReached{ false }, popLastTick{9},
    equilibriumTickCounter{0}
{
	InitializeAgents();
}

void Game::InitializeAgents() {
    Strategy* strategies[] = {
        new HardMajority(),
        new SoftMajority(),
        new TitForTwoTats(),
        new Grudger(),
        new Pavlov(),
        new TitForTat(),
        new Random(),
        new AlwaysDefect(),
        new AlwaysCooperate()
    };
    Color colors[] = { RED, GREEN, BLUE, MAGENTA, YELLOW, PINK, SKYBLUE, BEIGE, ORANGE };

    float x_coor[] = { 230, 475, 750 };
    float y_coor[] = { 230, 475, 750 };

    // Create agents in grid pattern
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            float x = x_coor[row % 3];
            float y = y_coor[col % 3];
            float vx = (rand() % 1000) / 1000.0f;
            float vy = 1 - vx;

            agents.push_back(new Agent(
                strategies[row * 3 + col],
                x, y,
                SPEED_MULTIPLIER * vx , SPEED_MULTIPLIER * vy,
                agent_radius, colors[row * 3 + col]
            ));
        }
    }
}


Game::~Game() {
	for (int i = 0; i < agents.Size(); i++)
		delete agents[i];
}

bool Game::isEquilibriumReached() const { return equilibriumTickCounter == MAX_EQUILIBRIUM_TICKS; }

void Game::update() {
    int s = agents.Size();
    if (popLastTick == s)
        equilibriumTickCounter++;
    else
        equilibriumTickCounter = 0;
    popLastTick = s;

    for (int i = 0; i < s; i++) {
        agents[i]->move(dimensions.x,dimensions.z,dimensions.y,dimensions.w);
        agents[i]->setHealth(agents[i]->getHealth() - DAMAGE_PER_TICK);//slow natural health decreament
        if (agents[i]->getHealth() <= 0) {
            agents.erase_idx(i); //killing an agent with 0 health
            s--;
        }
        else if(s<MAX_POPULATION)
            if (agents[i]->getHealth() >= MAX_HEALTH) {
            agents.push_back(agents[i]->child());
            agents[i]->setHealth(DEFAULT_HEALTH);
            agents[i]->setToPosVelocity();
            s++;
            }

        agents[i]->decreaseCooldown();
    }
    

    //match
    for (int i = 0; i < s; i++)
        for (int j = 0; j < s; j++)
            if(i!=j)
                if(agents[i]->getCooldown() == 0 && agents[j]->getCooldown() == 0)
                    if (agents[i]->overlap(agents[j]))
                        agents[i]->executeMatch(agents[j]);

}

void Game::draw() const{

    int s = agents.Size();
    for (int i = 0; i < s; i++) {
        agents[i]->draw();
    }

}

int Game::getCount(String strat) const {
    int ct = 0;
    int s = agents.Size();
    for (int i = 0; i < s; i++)
        if (agents[i]->getStrategy()->getName() == strat)
            ct++;
    return ct;
}

void Game::displayResults() const {
    ClearBackground(RAYWHITE);
    DrawText("EQUILLIBRIUM REACHED", 200, 400, 60, GREEN);
    
    String strats[] = { "HardMajority", "SoftMajority", "TitForTwoTats", "Grudger","Pavlov","TitForTat","Random","AlwaysDefect","AlwaysCooperate" };
    int pops[9];
    int maxIdx = 0;
    for (int i = 0; i < 9; i++) {
        pops[i] = getCount(strats[i]);
        if (pops[i] > pops[maxIdx])
            maxIdx = i;
    }

    String text = strats[maxIdx] + "Dominated !";
    DrawText(text.c_str(), 450, 500, 40, RED);
}