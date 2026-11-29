#pragma once
#include"Triangle.h"
#include "bank.h"
#include "Round.h"
#include"Square.h"
#include<string>

using namespace std;

class mode
{
public:
	mode();
	int user_name();
	void mode1();
	void mode2();
	void rewrite1();
	void rewrite2();
	void read1();
	void read2();
	void over();
	void ranking();
	void overall_ranking();
	void delete_user();
	void selector();
	~mode();

private:
	int Count = 0;
	int score = 0;
	string user;
};