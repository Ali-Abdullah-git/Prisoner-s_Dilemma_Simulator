#include "Pavlov.h"

Pavlov::Pavlov() : ReactiveStrategy("Pavlov"), lastMove{true} {}

bool Pavlov::makeMove() {
	if (betrayed) lastMove = !lastMove;
	return lastMove;
}
void Pavlov::softReset() {
	ReactiveStrategy::softReset();
	lastMove = true;
}
Strategy* Pavlov::getCopy() const {
	return new Pavlov();
}