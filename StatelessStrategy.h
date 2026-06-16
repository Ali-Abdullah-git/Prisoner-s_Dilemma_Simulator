#pragma once
#include "Strategy.h"
class StatelessStrategy :
    public Strategy
{
public:
    StatelessStrategy(String);
    void recordMove(bool, bool) final;
    void softReset() final;
};

