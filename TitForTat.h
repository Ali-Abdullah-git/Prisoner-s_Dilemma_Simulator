#pragma once
#include "ReactiveStrategy.h"
class TitForTat :
    public ReactiveStrategy
{
public:
    TitForTat();
    bool makeMove() final;
    Strategy* getCopy() const;
};

