#include "AlwaysCooperate.h"

AlwaysCooperate::AlwaysCooperate() : StatelessStrategy("AlwaysCooperate") {}

bool AlwaysCooperate::makeMove() { return true; }