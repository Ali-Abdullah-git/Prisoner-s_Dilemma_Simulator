#pragma once
#include "ReactiveStrategy.h"
class Pavlov :
    public ReactiveStrategy
{
private:
    bool lastMove;
public:
    Pavlov();
    bool makeMove() final;
    void softReset() final;
    Strategy* getCopy() const;
};

