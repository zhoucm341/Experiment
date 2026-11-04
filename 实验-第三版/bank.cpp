#include "bank.h"
#include "Graphic.h"
#include<iostream>
#include<cmath>  
#include<fstream>
#include<cstdio>
#include<cstdlib>
#include<ctime>
#include<string>
#include<iomanip>
using namespace std;


int f(float a, float b) {
	if (abs(a - b) <= 0.2) {
		return 1;
	}
	else {
		return 0;
	}
}


int bank::question() {
	myshape->C();
	cout << "输入周长：";
	cin >> myshape->get_C;
	if (myshape->get_C == 0.0) {
		return 0;
	}
	if (f(myshape->A_C, myshape->get_C)) {
		rw += 1;
		score++;
	}
	myshape->S();
	cout << "输入面积：";
	cin >> myshape->get_S;
	if (myshape->get_S == 0.0) {
		return 0;
	}
	if (f(myshape->A_S, myshape->get_S)) {
		rw += 2;
		score++;
	}
	
	return 1;
}

int bank::w_question() {
	myshape->C();
	myshape->S();
	if (rw == 0 || rw == 2) {
		
		cout << "输入周长：";
		cin >> myshape->get_C;
		if (myshape->get_C == 0.0) {
			return 0;
		}
		if (f(myshape->A_C, myshape->get_C)) {
			rw += 1;
			score++;
		}
	}
	if (rw == 0 || rw == 1) {
		
		cout << "输入面积：";
		cin >> myshape->get_S;
		if (myshape->get_S == 0.0) {
			return 0;
		}
		if (f(myshape->A_S, myshape->get_S)) {
			rw += 2;
			score++;
		}
	}
	return 1;
}

void bank::write(std::ofstream& ofs) {
	myshape->data(ofs);
	ofs << "周长答案：" << fixed << setprecision(1) << myshape->A_C << endl
		<< "输入周长：" << fixed << setprecision(1) << myshape->get_C << endl
		<< "面积答案：" << fixed << setprecision(1) << myshape->A_S << endl
		<< "输入面积：" << fixed << setprecision(1) << myshape->get_S << endl;
}

void bank::G(std::ofstream& ofs) {
	myshape->G(ofs);
}

void bank::put() {
	switch (rw) {
	case 0:
		cout << "周长  " << fixed << setprecision(1) << myshape->A_C << "			X" << endl
			<< "面积  " << fixed << setprecision(1) << myshape->A_S << "			X" << endl;
		break;
	case 1:
		cout << "周长  " << fixed << setprecision(1) << myshape->A_C << "			V" << endl
			<< "面积  " << fixed << setprecision(1) << myshape->A_S << "			X" << endl;
		break;
	case 2:
		cout << "周长  " << fixed << setprecision(1) << myshape->A_C << "			X" << endl
			<< "面积  " << fixed << setprecision(1) << myshape->A_S << "			V" << endl;
		break;
	case 3:
		cout << "周长  " << fixed << setprecision(1) << myshape->A_C << "			V" << endl
			<< "面积  " << fixed << setprecision(1) << myshape->A_S << "			V" << endl;
		break;
	}
	
}

void bank::w_put() {
	switch (rw) {
	case 0:
		cout << "周长  " << fixed << setprecision(1) << myshape->A_C << "			X" << endl
			<< "面积  " << fixed << setprecision(1) << myshape->A_S << "			X" << endl;
		break;
	case 1:
		cout << "面积  " << fixed << setprecision(1) << myshape->A_S << "			X" << endl;
		break;
	case 2:
		cout << "周长  " << fixed << setprecision(1) << myshape->A_C << "			X" << endl;
		break;
	}

}

