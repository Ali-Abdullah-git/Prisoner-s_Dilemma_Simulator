#include "Strategy.h"

Strategy::Strategy(String _n) : name{_n}, points{100} {}

String Strategy::getName() const { return name; }
float Strategy::getPoints() const { return points; }
void Strategy::display() const { cout << name << " : " << points << endl; }

int Strategy::getPayoff(bool MyMove, bool OpponentMove) {
	if (MyMove) return (OpponentMove) ? EQUAL : MIN;
	return (OpponentMove) ? MAX : LOW;
}
void Strategy::recordMove(bool MyMove, bool OpponentMove) {
	points += Strategy::getPayoff(MyMove, OpponentMove);
}

void Strategy::setPoints(float new_p) {
	points = new_p;
}