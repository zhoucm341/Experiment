#pragma once
#include "Graphic.h"
#include<vector>
#include<memory>
#include<fstream>

class Graphic;

class bank
{
private:
	std::unique_ptr<Graphic> myshape;
public:
	bank(std::unique_ptr<Graphic> shape) : myshape(std::move(shape)){}
	bank(const bank&) = delete;
	bank& operator=(const bank&) = delete;
	bank(bank&&) = default;
	bank& operator=(bank&&) = default;
	int type = 0;
	int rw=0;
	int score = 0;
	int w_question();
	int question();
	void write(std::ofstream& ofs);
	void put();
	void w_put();
	void G(std::ofstream& ofs);
	~bank() = default;
};

