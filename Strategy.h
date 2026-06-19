#pragma once
#include "MyString.h"

#define MIN 0
#define LOW 1
#define EQUAL 3
#define MAX 5

class Strategy
{
protected:
	String name;
	float points;

public:
	Strategy(String);
	String getName() const;
	float getPoints() const;
	void display() const;
	void setPoints(float new_p);

	static int getPayoff(bool, bool);

	virtual Strategy* getCopy() const = 0;
	virtual void recordMove(bool, bool) = 0;
	virtual bool makeMove() = 0;
	virtual void softReset() = 0;

};

