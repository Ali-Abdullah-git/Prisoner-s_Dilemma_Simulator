#pragma once
#include "StatelessStrategy.h"
class AlwaysDefect :
    public StatelessStrategy
{
public:
    AlwaysDefect();
    bool makeMove() final;
    Strategy* getCopy() const;
};

