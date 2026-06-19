#pragma once
#include "StatelessStrategy.h"
#include<cstdlib>

class Random :
    public StatelessStrategy
{
public:
    Random();
    bool makeMove() final;
    Strategy* getCopy() const;
};

