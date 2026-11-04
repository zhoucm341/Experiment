#pragma once
#include "Graphic.h"
#include<fstream>
class Round : public Graphic{
public:
	Round();
	Round(int Rt);
	void S() override;
	void C() override;
	void data(std::ofstream& ofs) override;
	void G(std::ofstream& ofs) override;
	~Round();
private:
	int R;
};