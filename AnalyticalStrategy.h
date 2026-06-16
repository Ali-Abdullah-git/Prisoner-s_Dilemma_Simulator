#pragma once
#include "Strategy.h"
#include "Vector.h"

class AnalyticalStrategy :
    public Strategy
{
protected:
    Vector<bool> history;

public:
    AnalyticalStrategy(String);
    void recordMove(bool, bool) final;
    void softReset() final;
};

