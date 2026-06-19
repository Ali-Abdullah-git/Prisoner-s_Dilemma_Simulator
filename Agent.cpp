#include "Agent.h"

const char* Agent::HistoryFile{ "history.txt" };

Agent::Agent(Strategy* strat, float x_coor, float y_coor, float vel_x, float vel_y, int rad, Color _color) :
	strategy(strat), position({ x_coor, y_coor }),
	velocity({ vel_x, vel_y }), radius(rad), color{ _color }, cooldown{0} {}

float Agent::getCooldown() const {
	return cooldown;
}
void Agent::decreaseCooldown() {
	if (cooldown == 0) return;
	cooldown -= COOLDOWN_DECREAMENT_PER_TICK;
}

Strategy* Agent::getStrategy() const {
	return strategy;
}

float Agent::getHealth() const {
	return strategy->getPoints();
}
void Agent::setHealth(float new_health) {
	strategy->setPoints(new_health);
}

void Agent::move(float boundLeft, float boundRight, float boundTop, float boundBottom) {
	if (position.x >= boundRight - radius) {
		position.x = boundRight - radius;
		velocity.x *= -1;
	}
	if (position.x <= boundLeft + radius) {
		position.x = boundLeft + radius;
		velocity.x *= -1;
	}
	if (position.y >= boundBottom - radius) {
		position.y = boundBottom - radius;
		velocity.y *= -1;
	}
	if (position.y <= boundTop + radius) {
		position.y = boundTop + radius;
		velocity.y *= -1;
	}
	position.x += velocity.x;
	position.y += velocity.y;
}

void Agent::draw() const {
	DrawCircle(position.x, position.y, radius, color);
	String str = String("Health") + (int)getHealth();
	DrawText(str.c_str(), position.x - 25, position.y - 15, 12, BLACK);
	str = String("Cooldown") + (int)cooldown;
	DrawText(str.c_str(), position.x - 25, position.y + 15, 12, BLACK);

}

bool Agent::overlap(const Agent* other) const {
	return (abs(this->position.x - other->position.x) < radius) && (abs(this->position.y - other->position.y) < radius);
}

void Agent::executeMatch(Agent* other) {
	bool b1, b2;
	int points1 = 0 , points2 = 0; //for history purpose

	this->strategy->softReset();
	other->strategy->softReset();

	for (int i = 0; i < MATCH_ROUNDS; i++) {
		b1 = this->strategy->makeMove();
		b2 = other->strategy->makeMove();

		this->strategy->recordMove(b1, b2);
		other->strategy->recordMove(b2, b1);

		points1 += Strategy::getPayoff(b1, b2);
		points2 += Strategy::getPayoff(b2, b1);
	}

	String msg = this->strategy->getName() + " vs " + other->strategy->getName() + " : " + points1 + " | " + points2;
	
	ofstream file(HistoryFile, ios::app);
	if (file.is_open()) {
		file << msg.c_str() << endl;
		file.close();
	}

	this->cooldown = 120;
	other->cooldown = 120;
}

Agent* Agent::child() const {
	Agent* ag = new Agent(this->strategy->getCopy(), position.x, position.y, -1 * abs(velocity.x), abs(velocity.y), radius, Color{color});
	ag->cooldown = 120;
	return ag;
}

void Agent::setToPosVelocity() {
	velocity.x = abs(velocity.x);
	velocity.y = abs(velocity.y);
}