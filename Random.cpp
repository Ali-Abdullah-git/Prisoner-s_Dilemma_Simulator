#include "Random.h"

Random::Random() : StatelessStrategy("Random") {}

bool Random::makeMove() { return rand() % 2; }
Strategy* Random::getCopy() const {
	return new Random();
}