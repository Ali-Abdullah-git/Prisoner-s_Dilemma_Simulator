#pragma once
#include "ReactiveStrategy.h"
class Grudger :
    public ReactiveStrategy
{
private:
    bool betrayedOnce;
public:
    Grudger();
    bool makeMove() final;
    void softReset() final;

    Strategy* getCopy() const;
};

