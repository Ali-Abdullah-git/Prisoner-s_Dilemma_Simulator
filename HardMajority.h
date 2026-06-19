#pragma once
#include "AnalyticalStrategy.h"
class HardMajority :
    public AnalyticalStrategy
{
public:
    HardMajority();
    bool makeMove() final;
    Strategy* getCopy() const;
};

