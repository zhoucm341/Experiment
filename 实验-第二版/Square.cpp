#include "Square.h"
#include<iostream>
#include<cmath>  
#include<fstream>
#include<cstdio>
#include<cstdlib>
#include<ctime>
#include<string>
#include<iomanip>
using namespace std;


Square::Square() {
	a = rand() % 10 + 1;
	b = rand() % 10 + 1;
}

Square::Square(int at, int bt) {
	a = at;
	b = bt;
}

void Square::C() {
	cout << "a=" << a << " b=" << b << endl;
	A_C = (a + b) * 2;
}

void Square::S() {
	A_S = a * b;
}

void Square::data(std::ofstream& ofs) {
	if (ofs.is_open()) {
		ofs << "·½ÐÎ" << endl << "a=" << a << "b=" << b << endl;
	}
}

void Square::G(std::ofstream& ofs) {
	ofs << a <<" " << b << endl;
}

Square::~Square() {

}