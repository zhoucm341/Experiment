#pragma once
#include"bank.h"
#include<fstream>
class Graphic{
public:
	Graphic();
	virtual void S() = 0;
	virtual void C() = 0;
	virtual void data(std::ofstream& ofs) = 0;
	virtual void G(std::ofstream& ofs) = 0;
	float A_S;
	float A_C;
	float get_S;
	float get_C;
	virtual ~Graphic() = default;
	
};