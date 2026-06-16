#include "AnalyticalStrategy.h"

AnalyticalStrategy::AnalyticalStrategy(String _n) : Strategy(_n) {}

void AnalyticalStrategy::recordMove(bool MyMove, bool OpponentMove) {
	Strategy::recordMove(MyMove, OpponentMove);
	history.push_back(OpponentMove);
}
void AnalyticalStrategy::softReset() { history.clear(); }