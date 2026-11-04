#include "mode.h"
#include"Graphic.h"
#include"bank.h"
#include<iostream>
#include<fstream>
#include<string>
#include<cstdlib>
#include<ctime>
#include<vector>
#include<array>
#include<algorithm>
#include<memory>
#include <sstream>
using namespace std;

vector<bank>banks;
vector<bank>banks_w;


bool deleteLastLines(const string& path, int n) {



	ifstream ifs(path);
	if (!ifs) return false;

	vector<string> lines;
	string line;
	while (getline(ifs, line))
		lines.push_back(line);
	ifs.close();

	lines.resize(lines.size() - n);

	ofstream ofs(path, ios::trunc);
	if (!ofs) return false;
	for (int i = 0; i < lines.size(); ++i) {
		ofs << lines[i];
		if (i + 1 < lines.size()) {
			ofs << '\n';
		}
	}
	return true;
}



mode::mode() {

}

void mode::mode1() { //全部
	int t;
	int k = 1;
	cout << endl << "输入题目数量：";
	cin >> t;
	for (int i = Count; i < t + Count;i++) {
		int n = rand() % 3;
		if (n == 0) {
			banks.emplace_back(make_unique<Triangle>());
			cout << "第" << i+1 << "题" << "三角形";
			banks[i].type = 0;
		}
		if (n == 1) {
			banks.emplace_back(make_unique<Round>());
			cout << "第" << i + 1 << "题" << "圆形";
			banks[i].type = 1;
		}
		if (n == 2) {
			banks.emplace_back(make_unique<Square>());
			cout << "第" << i + 1 << "题" << "方形";
			banks[i].type = 2;
		}
		banks[i].question();
	}
	
	for (int i = Count;i < t + Count;i++) {

		cout << "第" << i + 1 << "题：" << endl;
		banks[i].put();
		score = banks[i].score + score;
	}
	Count += t;
	
}

void mode::mode2() {//单独
	cout << endl;
	int x = 1;
	while (1) {
		int n = rand() % 3;
		if (n == 0) {
			banks.emplace_back(make_unique<Triangle>());
			cout << "第" << Count + 1 << "题" << "三角形";
			banks[Count].type = 0;
		}
		if (n == 1) {
			banks.emplace_back(make_unique<Round>());
			cout << "第" << Count + 1 << "题" << "圆形";
			banks[Count].type = 1;
		}
		if (n == 2) {
			banks.emplace_back(make_unique<Square>());
			cout << "第" << Count + 1 << "题" << "方形";
			banks[Count].type = 2;
		}
		x = banks[Count].question();
		if (x == 0) {
			banks.erase(banks.begin() + Count);
			break;
		}
		banks[Count].put();
		score = banks[Count].score + score;
		Count++;
	}
}



void mode::rewrite1() {
	cout << "全部（按1），错题（按2）：";
	int k;
	cin >> k;
	string fil;
	if (k == 1) {
		fil = "question.txt";
	}
	if (k == 2) {
		fil = "wrong.txt";
	}
	
	std::ifstream infile(fil,std::ios::app); // 假设你的文本文件叫 data.txt

	if (!infile.is_open()) {
		std::cout << "无法打开文件！请检查 data.txt 是否存在。\n";
		return;
	}
	std::string line;

	int i = 0;

	bool isEOF = false;

	// 循环读取文件，每次尝试读取完整的一组（3行）
	while (true) {
		// ================= 读取第一行：type =================
		do {
			if (!std::getline(infile, line)) {
				isEOF = true;
				break; // 读到文件尾，退出
			}
		} while (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos); // 跳过空行

		if (isEOF) break;

		int type = std::stoi(line); // 转换为整数

		// ================= 读取第二行：rw =================
		do {
			if (!std::getline(infile, line)) {
				isEOF = true;
				break;
			}
		} while (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos);

		if (isEOF) break;

		int rw = std::stoi(line);

		// ================= 读取第三行：a, b, c =================
		do {
			if (!std::getline(infile, line)) {
				isEOF = true;
				break;
			}
		} while (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos);

		if (isEOF) break;

		// 关键：先默认全部赋值为 -1
		int a = -1, b = -1, c = -1;
		std::istringstream iss(line); // 用字符串流来解析这一行

		// 根据 type 的值提取数字，解析失败也不会崩溃，变量会保持 -1
		if (type == 0) {
			iss >> a >> b >> c;
			banks_w.emplace_back(make_unique<Triangle>(a, b, c));
			banks_w[i].type = type;
			banks_w[i].rw = rw;
		}
		else if (type == 1) {
			iss >> a;
			banks_w.emplace_back(make_unique<Round>(a));
			banks_w[i].type = type;
			banks_w[i].rw = rw;
		}
		else if (type == 2) {
			iss >> a >> b;
			banks_w.emplace_back(make_unique<Square>(a, b));
			banks_w[i].type = type;
			banks_w[i].rw = rw;
		}
		else {
			std::cout << "警告: 未知的图形类型 " << type << "\n";
		}

		// 将解析好的一组数据存入 vector
		
		i++;
	}
	infile.close();
	cout << "重做方式（1）（2）(按0退出)：";
	int f;
	int t=0;
	cin >> f;
	if (f == 1) {
		int x;
		for (int j = 0;j <= i;j++) {
			cout << "第" << j + 1 << "题" ;
			if (banks_w[j].type == 0) cout << "三角形";
			if (banks_w[j].type == 1) cout << "圆形";
			if (banks_w[j].type == 2) cout << "方形";
			if (k == 1) {
				x = banks_w[j].question();
			}
			else{
				x = banks_w[j].w_question();
			}
			if (x == 0) {
				t = j;
				break;
			}
		}
		ofstream wro("wrong.txt");
		ofstream gal("Gallery.txt");
		for (int j = 0;j <= t;j++) {
			cout << "第" << j + 1 << "题：" << endl;
			if (k == 1) {
				banks_w[j].put();
			}
			else {
				banks_w[j].w_put();
			}
		}
		for (int j = 0;j <= i;j++) {
			if (banks_w[j].rw == 0) {
				banks_w[j].write(wro);
				wro << endl;
			}


			gal << banks_w[j].type << endl
				<< banks_w[j].rw << endl;
			banks_w[j].G(gal);
			gal << endl;
		}
		infile.close();
	}

	if (f == 2) {
		int x;
		for (int j = 0;j <= i;j++) {
			cout << "第" << j + 1 << "题";
			if (banks_w[j].type == 0) cout << "三角形";
			if (banks_w[j].type == 1) cout << "圆形";
			if (banks_w[j].type == 2) cout << "方形";
			if (k == 1) {
				x = banks_w[j].question();
			}
			else {
				x = banks_w[j].w_question();
			}
			if (k == 1) {
				banks_w[j].put();
			}
			else {
				banks_w[j].w_put();
			}

			if (x == 0) {
				t = j;
				break;
			}
		}
		ofstream wro("wrong.txt");
		ofstream gal("Gallery.txt");
		for (int j = 0;j <= i;j++) {
			if (banks_w[j].rw == 0) {
				banks_w[j].write(wro);
				wro << endl;
			}


			gal << banks_w[j].type << endl
				<< banks_w[j].rw << endl;
			banks_w[j].G(gal);
			gal << endl;
		}
		infile.close();
	}
}

void mode::rewrite2() {
	cout << "全部（按1），错题（按2）：";
	int k;
	cin >> k;
	cout << "重做方式（1）（2）(按0退出)：";
	int f;
	int t = 0;
	cin >> f;
	if (f == 1) {
		int x;
		for (int j = 0;j <= Count;j++) {
			cout << "第" << j + 1 << "题";
			if (banks[j].type == 0) cout << "三角形";
			if (banks[j].type == 1) cout << "圆形";
			if (banks[j].type == 2) cout << "方形";
			if (k == 1) {
				x = banks[j].question();
			}
			else {
				x = banks[j].w_question();
			}
			if (x == 0) {
				t = j;
				break;
			}
		}
	}
	if (f == 2) {
		int x;
		for (int j = 0;j <= Count;j++) {
			cout << "第" << j + 1 << "题";
			if (banks[j].type == 0) cout << "三角形";
			if (banks[j].type == 1) cout << "圆形";
			if (banks[j].type == 2) cout << "方形";
			if (k == 1) {
				x = banks[j].question();
			}
			else {
				x = banks[j].w_question();
			}
			if (k == 1) {
				banks[j].put();
			}
			else {
				banks[j].w_put();
			}

			if (x == 0) {
				t = j;
				break;
			}
		}
	}
}



void mode::over() {
	ofstream que("question.txt", ios::app);
	ofstream wro("wrong.txt", ios::app);
	ofstream gal("Gallery.txt", ios::app);
	if (!gal)
	{
		cout << "Gallery文件打开失败！" << endl;
		return;
	}
	if (!que)
	{
		cout << "question文件打开失败！" << endl;
		return;
	}
	if (!wro)
	{
		cout << "wrong文件打开失败！" << endl;
		return;
	}
	for (int i = 0;i < Count;i++) {

		cout << "第" << i + 1 << "题：" << endl;
		banks[i].put();

		if (banks[i].rw == 0) {
			banks[i].write(wro);
			wro << endl;
		}
		banks[i].write(que);
		que << endl;
		gal << banks[i].type << endl
			<< banks[i].rw << endl;
		banks[i].G(gal);
		gal << endl;
	}

	que.close();
	wro.close();

	cout << "本轮得分：" << score << endl;
}

void mode::read1() {
	ifstream fin;
	fin.open("question.txt", ios::in);
	if (!fin.is_open())
	{
		cout << "文件打开失败！" << endl;
		return;
	}
	string line;
	int count = 0;
	while (getline(fin, line))
	{
		cout << line << endl;
		count++;
	}
	/*cout << "共读取 " << count / 3 << " 题" << endl;*/
	fin.close();
}

void mode::read2() {
	ifstream fin;
	fin.open("wrong.txt", ios::in);
	if (!fin.is_open())
	{
		cout << "文件打开失败！" << endl;
		return;
	}
	string line;
	int count = 0;
	while (getline(fin, line))
	{
		cout << line << endl;
		count++;
	}
	/*cout << "共读取 " << count / 3 << " 题" << endl;*/
	fin.close();
}

mode::~mode() {

}