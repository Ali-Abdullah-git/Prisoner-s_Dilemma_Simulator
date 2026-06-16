#pragma once
#include "Strategy.h"
class ReactiveStrategy :
    public Strategy
{
protected:
    bool betrayed;

public:
    ReactiveStrategy(String);
    void recordMove(bool, bool) override;
    void softReset() override;
};

