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

	static int getPayoff(bool, bool);

public:
	Strategy(String);
	String getName() const;
	float getPoints() const;
	void display() const;


	virtual void recordMove(bool, bool) = 0;
	virtual bool makeMove() = 0;
	virtual void softReset() = 0;

	void setPoints(float new_p);
};

