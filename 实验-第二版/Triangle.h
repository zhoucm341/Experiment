#pragma once
#include "Graphic.h"
#include<fstream>
class Triangle : public Graphic{
public:
	Triangle();
	Triangle(int at, int bt, int ct);
	void S() override;
	void C() override;
	void data(std::ofstream& ofs) override;
	void G(std::ofstream& ofs) override;
	~Triangle();
private:
	int a;
	int b;
	int c;
};