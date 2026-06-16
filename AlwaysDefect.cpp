#include "AlwaysDefect.h"

AlwaysDefect::AlwaysDefect() : StatelessStrategy("AlwaysDefect") {}

bool AlwaysDefect::makeMove() { return false; }