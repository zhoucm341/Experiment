#include "Triangle.h"
#include<iostream>
#include<cmath>  
#include<fstream>
#include<cstdio>
#include<cstdlib>
#include<ctime>
#include<string>
#include<iomanip>
using namespace std;


int IsTri(int a, int b, int c) {
	int n = 0;
	if (a + b > c && a + c > b && b + c > a) {
		n = 1;
	}
	return n;
}

Triangle::Triangle() {
	do {
		a = rand() % 10 + 1;
		b = rand() % 10 + 1;
		c = rand() % 10 + 1;
	} while (!IsTri(a, b, c));
}

Triangle::Triangle(int at, int bt, int ct) {
	a = at;
	b = bt;
	c = ct;
}


void Triangle::C() {

	
	cout << "a=" << a << " b=" << b << " c=" << c << endl;
	A_C = a + b + c;
	
}

void Triangle::S() {
	float n = (a + b + c) / 2.0;
	A_S = sqrt(n * (n - a) * (n - b) * (n - c));
	/*return Tri_S;*/
}

void Triangle::data(std::ofstream& ofs) {
	if (ofs.is_open()) {
		ofs << "Èý½ÇÐÎ" << endl << "a=" << a << "b=" << b << "c=" << c << endl;
	}
}

void Triangle::G(std::ofstream& ofs) {
	ofs << a<<" " << b <<" " << c << endl;
}

Triangle::~Triangle() {

}
