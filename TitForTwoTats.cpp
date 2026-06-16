#include "TitForTwoTats.h"

TitForTwoTats::TitForTwoTats() : AnalyticalStrategy("TitForTwoTats") {}

bool TitForTwoTats::makeMove() {
	int s = history.Size();
	if (s < 2) return true;
	return history[s - 1] || history[s - 2];
}