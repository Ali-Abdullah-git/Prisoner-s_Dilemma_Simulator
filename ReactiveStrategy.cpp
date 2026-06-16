#include "ReactiveStrategy.h"

ReactiveStrategy::ReactiveStrategy(String _n) : Strategy(_n), betrayed{ false } {}

void ReactiveStrategy::recordMove(bool MyMove, bool OpponentMove) {
	Strategy::recordMove(MyMove, OpponentMove);
	betrayed = !OpponentMove;
}
void ReactiveStrategy::softReset() { betrayed = false; }