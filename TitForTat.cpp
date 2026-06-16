#include "TitForTat.h"

TitForTat::TitForTat() : ReactiveStrategy("TitForTat") {}

bool TitForTat::makeMove() {
	return !betrayed;
}