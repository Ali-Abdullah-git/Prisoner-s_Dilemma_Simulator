#include "AlwaysCooperate.h"

AlwaysCooperate::AlwaysCooperate() : StatelessStrategy("AlwaysCooperate") {}

bool AlwaysCooperate::makeMove() { return true; }
Strategy* AlwaysCooperate::getCopy() const {
	return new AlwaysCooperate();
}