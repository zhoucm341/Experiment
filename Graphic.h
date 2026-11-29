#pragma once
#include"bank.h"
#include<fstream>
class Graphic{
public:
	Graphic();
	virtual void S() = 0;
	virtual void C() = 0;
	virtual void G(std::ofstream& ofs) = 0;
	float A_S = 0;
	float A_C = 0;
	float get_S = 0;
	float get_C = 0;
	virtual ~Graphic() = default;
	
};