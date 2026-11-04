#include "Round.h"
#include<iostream>
#include<cmath>  
#include<fstream>
#include<cstdio>
#include<cstdlib>
#include<ctime>
#include<string>
#include<iomanip>
using namespace std;
#define PI 3.1415


Round::Round() {
	R = rand() % 10 + 1;
}

Round::Round(int Rt) {
	R = Rt;
}

void Round::C() {
	cout << "R=" << R << endl;
	A_C = 2.0 * PI * R;
}

void Round::S() {
	A_S =(float) PI * R * R;
}

void Round::data(std::ofstream& ofs) {
	if (ofs.is_open()) {
		ofs << "т╡пн" << endl << "R=" << R << endl;
	}
}

void Round::G(std::ofstream& ofs) {
	ofs << R << endl;
}

Round::~Round() {

}