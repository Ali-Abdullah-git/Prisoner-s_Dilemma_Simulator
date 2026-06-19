#include "SoftMajority.h"

SoftMajority::SoftMajority() : AnalyticalStrategy("SoftMajority") {}

bool SoftMajority::makeMove() {
	return ( history.count(true) * 2) >= history.Size();
}
Strategy* SoftMajority::getCopy() const {
	return new SoftMajority();
}