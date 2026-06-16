#include "Game.h"

Game::Game(float x_begin, float y_begin, float x_end, float y_end, int ag_rad, float ag_speed) :
    dimensions({ x_begin, y_begin, x_end, y_end}), agent_radius{ag_rad} , agent_speed{ag_speed}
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

    int x_coor[] = { 230, 475, 750 };
    int y_coor[] = { 230, 475, 750 };

    // Create agents in grid pattern
    int idx = 0;
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            int x = x_coor[row % 3];
            int y = y_coor[col % 3];

            agents.push_back(new Agent(
                strategies[idx++],
                x, y,
                agent_speed, agent_speed,
                agent_radius, colors[row * 3 + col]
            ));
        }
    }
}


Game::~Game() {
	for (int i = 0; i < agents.Size(); i++)
		delete agents[i];
}

void Game::update() {
    for (int i = 0; i < agents.Size(); i++) {
        agents[i]->move(dimensions.x,dimensions.y,dimensions.z,dimensions.w);
        agents[i]->setHealth(agents[i]->getHealth() - DAMAGE_PER_TICK);//slow natural health decreament
        if (agents[i]->getHealth() <= 0)
            agents.erase_idx(i); //killing an agent with 0 health
        else if (agents[i]->getHealth() >= MAX_HEALTH) {
            agents.push_back(agents[i]->child());
            agents[i]->setHealth(MAX_HEALTH / 2);
            agents[i]->setToPosVelocity();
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