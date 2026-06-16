#include "Grudger.h"

Grudger::Grudger() : ReactiveStrategy("Grudger"), betrayedOnce{ false } {}

bool Grudger::makeMove() {
	if (betrayed)
		betrayedOnce = true;
	return !betrayedOnce;
}
void Grudger::softReset() {
	ReactiveStrategy::softReset();
	betrayedOnce = false;
}