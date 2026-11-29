#include<iostream>
#include<cstdlib>
#include<ctime>
#include"mode.h"
using namespace std;


int main() {
	srand(time(NULL));
	mode x;
	x.selector();
	return 0;
}