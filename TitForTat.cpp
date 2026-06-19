#include "TitForTat.h"

TitForTat::TitForTat() : ReactiveStrategy("TitForTat") {}

bool TitForTat::makeMove() {
	return !betrayed;
}
Strategy* TitForTat::getCopy() const {
	return new TitForTat();
}