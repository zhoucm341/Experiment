#pragma once
#include"Triangle.h"
#include "bank.h"
#include "Round.h"
#include"Square.h"


class mode
{
public:
	mode();
	void mode1();
	void mode2();
	void rewrite1();
	void rewrite2();
	void read1();
	void read2();
	void over();
	~mode();

private:
	int Count = 0;
	int score = 0;
};