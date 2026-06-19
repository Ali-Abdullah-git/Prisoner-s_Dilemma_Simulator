#pragma once
#include "AnalyticalStrategy.h"
class SoftMajority :
    public AnalyticalStrategy
{
public:
    SoftMajority();
    bool makeMove() final;
    Strategy* getCopy() const;
};

