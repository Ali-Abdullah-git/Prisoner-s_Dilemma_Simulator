#include "StatelessStrategy.h"

StatelessStrategy::StatelessStrategy(String _n) : Strategy(_n) {}

void StatelessStrategy::recordMove(bool MyMove, bool OpponentMove) {
	Strategy::recordMove(MyMove, OpponentMove);
}
void StatelessStrategy::softReset() {}