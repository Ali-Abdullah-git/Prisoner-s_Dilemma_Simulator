#include "Random.h"

Random::Random() : StatelessStrategy("Random") {}

bool Random::makeMove() { return rand() % 2; }