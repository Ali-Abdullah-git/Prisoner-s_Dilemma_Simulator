#pragma once
#include "StatelessStrategy.h"
class AlwaysCooperate :
    public StatelessStrategy
{
public:
    AlwaysCooperate();
    bool makeMove() final;
    Strategy* getCopy() const;
};

