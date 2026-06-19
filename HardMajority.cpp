#include "HardMajority.h"

HardMajority::HardMajority() : AnalyticalStrategy("HardMajority") {}

bool HardMajority::makeMove() {
	return (history.count(true) * 10) >= (history.Size() * 7 );
}

Strategy* HardMajority::getCopy() const {
	return new HardMajority();
}