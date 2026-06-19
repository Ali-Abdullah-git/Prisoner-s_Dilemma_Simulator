#include "AlwaysDefect.h"

AlwaysDefect::AlwaysDefect() : StatelessStrategy("AlwaysDefect") {}

bool AlwaysDefect::makeMove() { return false; }
Strategy* AlwaysDefect::getCopy() const {
	return new AlwaysDefect();
}