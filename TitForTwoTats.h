#pragma once
#include "AnalyticalStrategy.h"
class TitForTwoTats :
    public AnalyticalStrategy
{
public:
    TitForTwoTats();
    bool makeMove() final;
    Strategy* getCopy() const;
};

