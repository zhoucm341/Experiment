#pragma once
#include "Graphic.h"
#include<fstream>
class Square : public Graphic{
public:
	Square();
	Square(int at, int bt);
	void S() override;
	void C() override;
	void data(std::ofstream& ofs) override;
	void G(std::ofstream& ofs) override;
	~Square();
private:
	int a;
	int b;
};