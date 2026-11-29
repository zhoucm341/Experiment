#include "mode.h"
#include"Graphic.h"
#include"bank.h"
#include<iostream>
#include<fstream>
#include<filesystem>
#include<string>
#include<cstdlib>
#include<ctime>
#include<vector>
#include<array>
#include<algorithm>
#include<memory>
#include <sstream>
#include <cstdio>
using namespace std;

vector<bank>banks;
vector<bank>re_banks;

struct user_Roster
{
	string name;
	int score;
};

vector<user_Roster>users;

vector<int>ran;

// 一道题的得分就是它答对的项数：周长对1分、面积对1分
static int pop_count(int rw) {
	return ((rw & 1) ? 1 : 0) + (((rw & 2) ? 1 : 0));
}

std::vector<int> computeRanks(const std::vector<user_Roster>& students) {
	std::vector<int> ranks(students.size());
	int rank = 0;
	int lastScore = -1;
	for (int i = 0; i < (int)students.size(); ++i) {
		if (students[i].score != lastScore) {
			rank = i + 1;
			lastScore = students[i].score;
		}
		ranks[i] = rank;
	}
	return ranks;
}

int re_ranking(string a, int b) {
	int t = -1;
	users.clear();
	ran.clear();
	ifstream file("Roster.txt");
	if (!file.is_open()) {
		cout << "无法打开" << endl;
		return -1;
	}
	string name, line;
	while (getline(file, name) && getline(file, line)) {
		if (!name.empty() && name.back() == '\r') name.pop_back();
		if (name.empty()) break;
		int n = atoi(line.c_str());
		if (a == name) {
			n = b;
		}
		users.push_back({ name,n });
	}

	sort(users.begin(), users.end(), [](const user_Roster& a, const user_Roster& b) {
		return a.score > b.score;
		});

	ran = computeRanks(users);
	file.close();


	ofstream fin("Roster.txt");
	if (!fin.is_open()) {
		cout << "无法打开" << endl;
		return -1;
	}
	for (int i = 0;i < (int)users.size();i++) {
		fin << users[i].name << endl << users[i].score << endl;
		if (a == users[i].name) {
			t = i;
		}
	}
	fin.close();
	return t;

}


mode::mode() {

}

int mode::user_name() {
	cout << "已有账号（0）创建账号（1）" << endl;
	cout << "请输入：";
	int n;
	if (!(cin >> n)) {
		if (cin.eof()) return -1;
		cin.clear();
		string dummy;
		getline(cin, dummy);
		cout << "输入无效，请重新选择。" << endl;
		return user_name();
	}
	if (n == 0) {
		cout << "请输入账号名：";
		while (1) {
			if (!(cin >> user)) {                 // 判断输入中断或非法字符跳出循环
				if (cin.eof()) return -1;
				cin.clear();
				string dummy;
				getline(cin, dummy);
				cout << "输入无效，请重新选择。" << endl;
				return user_name();
			}
			fstream gal(user, ios::in | ios::out);
			if (!gal)
			{
				cout << "不存在该用户，请重新输入：";
				continue;
			}
			gal.close();
			break;
		}
	}
	else if (n == 1) {
		ofstream Roster("Roster.txt", ios::app);
		cout << "请输入账号名：";
		while (1) {
			if (!(cin >> user)) {
				Roster.close();
				if (cin.eof()) return -1;
				cin.clear();
				string dummy;
				getline(cin, dummy);
				cout << "输入无效，请重新选择。" << endl;
				return user_name();
			}
			if (filesystem::exists(user)) {
				cout << "用户已存在,请重新输入：";
				continue;
			}
			ofstream gal(user, ios::app);
			if (!gal)
			{
				Roster.close();
				cout << "创建失败！！！" << endl;
				return -1;
			}
			gal << user << endl;
			gal << -1 << " " << 0 << endl;
			Roster << user << endl;
			Roster << 0 << endl;
			gal.close();
			Roster.close();
			break;
		}
	}
	else {
		cout << "输入无效，请重新选择。" << endl;
		return user_name();
	}
	return n;
}

void mode::mode1() {
	int start = Count;
	int t;
	cout << endl << "输入题目数量：";
	if (!(cin >> t) || t <= 0) { return; }
	for (int i = 0; i < t; ++i) {
		int n = rand() % 3;
		if (n == 0) {
			banks.emplace_back(make_unique<Triangle>());
			banks[Count].type = 3;
			cout << "第" << Count + 1 << "题" << "三角形";
		}
		if (n == 1) {
			banks.emplace_back(make_unique<Round>());
			banks[Count].type = 1;
			cout << "第" << Count + 1 << "题" << "圆形";
		}
		if (n == 2) {
			banks.emplace_back(make_unique<Square>());
			banks[Count].type = 2;
			cout << "第" << Count + 1 << "题" << "方形";
		}
		if (banks[Count].question() == 0) {
			banks.erase(banks.begin() + Count);     // 按0视为放弃该题，放弃记录
			cout << "本题已放弃，不计入成绩。" << endl;
		}
		else {
			Count++;
		}
	}
	for (int i = start; i < Count; ++i) {
		cout << "第" << i + 1 << "题：" << endl;
		banks[i].put();
	}
}

void mode::mode2() {//单独
	cout << endl;
	int x = 1;
	while (1) {
		int n = rand() % 3;
		if (n == 0) {
			banks.emplace_back(make_unique<Triangle>());
			cout << "第" << Count + 1 << "题" << "三角形";
			banks[Count].type = 3;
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
			cout << "本题已放弃，不计入成绩。" << endl; 
			break;
		}
		banks[Count].put();
		
		Count++;
	}
}



void mode::rewrite1() {
	re_banks.clear();
	ifstream fin;
	fin.open(user);
	if (!fin.is_open())
	{
		cout << "文件打开失败！" << endl;
		return;
	}
	struct Rec { int type; int rw; string ac, gc, as, gs, side; };
	vector<Rec> recs;
	string name;
	int Ranking, user_score;
	if (!getline(fin, name)) {
		cout << "无此用户" << endl;
		return;
	}
	if (!name.empty() && name.back() == '\r') name.pop_back();
	fin >> Ranking;
	fin >> user_score;
	int type, rw;
	while (fin >> type) {
		if (!(fin >> rw)) break;
		string ac, gc, as, gs;
		if (!(fin >> ac >> gc >> as >> gs)) break;
		string side;
		bool ok = true;
		for (int t = 0; t < type; ++t) {
			int v;
			if (!(fin >> v)) { ok = false; break; }
			if (t) side += " ";
			side += to_string(v);
		}
		if (!ok) break;
		Rec r;
		r.type = type; r.rw = rw; r.ac = ac; r.gc = gc; r.as = as; r.gs = gs; r.side = side;
		recs.push_back(r);
	}
	fin.close();

	if (recs.empty()) {
		cout << "暂无可重做的历史题目。" << endl;
		return;
	}

	// 按记录重建题目，并把旧的作答情况（rw、上次输入的周长/面积）恢复回来
	for (int i = 0; i < (int)recs.size(); ++i) {
		int s[3] = { 0,0,0 };
		istringstream ss(recs[i].side);
		for (int t = 0; t < recs[i].type && t < 3; ++t) { ss >> s[t]; }
		if (recs[i].type == 1) {
			re_banks.emplace_back(make_unique<Round>(s[0]));
		}
		else if (recs[i].type == 2) {
			re_banks.emplace_back(make_unique<Square>(s[0], s[1]));
		}
		else {
			re_banks.emplace_back(make_unique<Triangle>(s[0], s[1], s[2]));
		}
		re_banks[i].type = recs[i].type;
		re_banks[i].rw = recs[i].rw;
		re_banks[i].score = pop_count(recs[i].rw);
		re_banks[i].restore_answers((float)atof(recs[i].gc.c_str()), (float)atof(recs[i].gs.c_str()));
	}

	cout << "全部（按1），错题（按2）：";
	int k;
	if (!(cin >> k)) { return; }
	cout << "重做方式（1）（2）(按0退出)：";
	int f;
	if (!(cin >> f)) { return; }
	if (f != 1 && f != 2) { return; }

	vector<int> asked;
	vector<char> done(recs.size(), 0);
	for (int j = 0; j < (int)re_banks.size(); ++j) {
		if (k == 2 && re_banks[j].rw == 3) continue;          // 跳过已全对的题
		cout << "第" << j + 1 << "题";
		if (re_banks[j].type == 3) cout << "三角形";
		if (re_banks[j].type == 1) cout << "圆形";
		if (re_banks[j].type == 2) cout << "方形";
		int old_rw = re_banks[j].rw;
		if (k == 1) { re_banks[j].rw = 0; re_banks[j].score = 0; }   // 全部模式：整题重新判定
		int x = (k == 1) ? re_banks[j].question() : re_banks[j].w_question();
		if (x == 0) {                                               // 中途退出：本题记录保持不变
			re_banks[j].rw = old_rw;
			re_banks[j].score = pop_count(old_rw);
			break;
		}
		re_banks[j].score = pop_count(re_banks[j].rw);
		done[j] = 1;
		asked.push_back(j);
		if (f == 2) re_banks[j].put();
	}
	if (f == 1) {
		for (int i = 0; i < (int)asked.size(); ++i) {
			re_banks[asked[i]].put();
		}
	}

	// 总分只对被重做的题做差值更新，没重做的题记录原样保留
	int old_points = 0, new_points = 0;
	for (int j = 0; j < (int)recs.size(); ++j) {
		if (!done[j]) continue;
		old_points += pop_count(recs[j].rw);
		new_points += pop_count(re_banks[j].rw);
	}
	int new_total = user_score - old_points + new_points;
	if (new_total < 0) new_total = 0;

	int h = re_ranking(name, new_total);
	Ranking = (h >= 0 && h < (int)ran.size()) ? ran[h] : 0;

	string temp_file = "data.txt";
	ofstream fout(temp_file);
	if (!fout.is_open()) { 
		cout << "文件写入失败！" << endl; 
		return; 
	}
	fout << name << endl;
	fout << Ranking << " " << new_total << endl;
	for (int j = 0; j < (int)recs.size(); ++j) {
		if (done[j]) {
			fout << re_banks[j].type << endl
				<< re_banks[j].rw << endl;
			re_banks[j].Graphic_data(fout);
			fout << endl;
		}
		else {
			fout << recs[j].type << endl
				<< recs[j].rw << endl
				<< recs[j].ac << endl
				<< recs[j].gc << endl
				<< recs[j].as << endl
				<< recs[j].gs << endl
				<< recs[j].side << endl
				<< endl;
		}
	}
	fout.close();
	remove(user.c_str());
	rename(temp_file.c_str(), user.c_str());
}

void mode::rewrite2() {
	if (banks.empty()) {
		cout << "无题目" << endl;
		return;
	}
	cout << "全部（按1），错题（按2）：";
	int k;
	if (!(cin >> k)) { return; }
	cout << "重做方式（1）（2）(按0退出)：";
	int f;
	if (!(cin >> f)) { return; }
	if (f != 1 && f != 2) { return; }
	vector<int> asked;
	for (int j = 0; j < Count; ++j) {
		if (k == 2 && banks[j].rw == 3) continue;             // 错题模式跳过已全对的题
		cout << "第" << j + 1 << "题";
		if (banks[j].type == 3) cout << "三角形";
		if (banks[j].type == 1) cout << "圆形";
		if (banks[j].type == 2) cout << "方形";
		int old_rw = banks[j].rw;
		if (k == 1) { banks[j].rw = 0; banks[j].score = 0; }   // 全部模式：整题重新判定
		int x = (k == 1) ? banks[j].question() : banks[j].w_question();
		if (x == 0) {
			banks[j].rw = old_rw;
			banks[j].score = pop_count(old_rw);
			break;
		}
		banks[j].score = pop_count(banks[j].rw);         
		asked.push_back(j);
		if (f == 2) banks[j].put();
	}
	if (f == 1) {
		for (int i = 0; i < (int)asked.size(); ++i) {
			banks[asked[i]].put();
		}
	}
}

void mode::over() {
	for (int i = 0;i < Count;i++) {
		score = banks[i].score + score;
	}
	
	ifstream fin(user);
	if (!fin.is_open()) {
		return;
	}
	string name;
	getline(fin, name);
	int ranking, user_score;
	fin >> ranking >> user_score;
	user_score = user_score + score;
	int h = re_ranking(name, user_score);
	ranking = (h >= 0 && h < (int)ran.size()) ? ran[h] : 0;

	/*string dummy;
	getline(fin, dummy);*/
	string temp_file = "data.txt";
	ofstream fout(temp_file);
	fout << name << endl;
	fout << ranking << " " << user_score << endl;
	fout << fin.rdbuf();
	fin.close();
	fout.close();
	remove(user.c_str());
	rename(temp_file.c_str(), user.c_str());

	ofstream gal(user, ios::app);
	if (!gal)
	{
		cout << "文件打开失败！" << endl;
		return;
	}
	for (int i = 0;i < Count;i++) {


		gal << banks[i].type << endl
			<< banks[i].rw << endl;
		banks[i].Graphic_data(gal);
		gal << endl;
		
	}

	gal.close();

	cout << "本轮得分：" << score << endl;
	cout << "总分：" << user_score << endl;
}


void mode::ranking() {

	users.clear();
	ran.clear();
	ifstream file("Roster.txt");
	if (!file.is_open()) {
		cout << "无法打开" << endl;
		return;
	}
	string name, line;
	while (getline(file, name) && getline(file, line)) {
		if (!name.empty() && name.back() == '\r') name.pop_back();
		if (name.empty()) break;
		int n = atoi(line.c_str());
		users.push_back({ name,n });
	}

	sort(users.begin(), users.end(), [](const user_Roster& a, const user_Roster& b) {
		return a.score > b.score;
		});

	ran = computeRanks(users);
	file.close();


	ofstream fin("Roster.txt");
	if (!fin.is_open()) {
		cout << "无法打开" << endl;
		return;
	}
	for (int i = 0;i < (int)users.size();i++) {
		fin << users[i].name << endl << users[i].score << endl;
		if (user == users[i].name) {
			cout << "当前排名：" << ran[i] << "  （不计本轮题目得分）" << endl;
		}
	}
	fin.close();
}

void mode::overall_ranking() {
	users.clear();
	ran.clear();
	ifstream file("Roster.txt");
	if (!file.is_open()) {
		cout << "无法打开" << endl;
		return;
	}
	string name, line;
	while (getline(file, name) && getline(file, line)) {
		if (!name.empty() && name.back() == '\r') name.pop_back();
		if (name.empty()) break;
		int n = atoi(line.c_str());
		users.push_back({ name,n });
	}

	sort(users.begin(), users.end(), [](const user_Roster& a, const user_Roster& b) {
		return a.score > b.score;
		});

	ran = computeRanks(users);
	file.close();


	ofstream fin("Roster.txt");
	if (!fin.is_open()) {
		cout << "无法打开" << endl;
		return;
	}
	for (int i = 0;i < (int)users.size();i++) {
		fin << users[i].name << endl << users[i].score << endl;
		cout << ran[i] << " " << users[i].name << "	" << users[i].score << endl;
	}

	fin.close();
	cout << "（以上排名不计本轮题目得分）" << endl;
}

void mode::delete_user() {
	users.clear();
	ran.clear();
	ifstream file("Roster.txt");
	if (!file.is_open()) {
		cout << "无法打开" << endl;
		return;
	}
	string name, line;
	while (getline(file, name) && getline(file, line)) {
		if (!name.empty() && name.back() == '\r') name.pop_back();
		if (name.empty()) break;
		int n = atoi(line.c_str());
		if (user != name) {
			users.push_back({ name,n });
		}	
	}
	ofstream fin("Roster.txt");
	if (!fin.is_open()) {
		cout << "无法打开" << endl;
		return;
	}
	for (int i = 0;i < (int)users.size();i++) {
		fin << users[i].name << endl << users[i].score << endl;
	}
	fin.close();
	error_code ec;
	filesystem::remove(user, ec);
	if (ec) {
		cout << "删除失败：" << ec.message() << endl;
	}
}

void mode::read1() {
	ifstream fin;
	fin.open(user, ios::in);
	if (!fin.is_open())
	{
		cout << "文件打开失败！" << endl;
		return;
	}
	string name;
	int Ranking, score_user;
	int type;
	int rw;
	float A_C, C, A_S, S;
	
	if (!getline(fin, name)) {
		cout << "无用户" << endl;
		return;
	}
	fin >> Ranking;
	fin >> score_user;
	while (fin >> type) {
		int side[3] = { 0 };
		fin >> rw;
		fin >> A_C;
		fin >> C;
		fin >> A_S;
		fin >> S;
		for (int i = 0;i < type;++i) {
			fin >> side[i];
		}
		if (type == 1) {
			cout << "圆 R=" << side[0] << endl;
		}
		else if (type == 2) {
			cout << "方形 a=" << side[0] << " b=" << side[1] << endl;
		}
		else if (type == 3) {
			cout << "三角形 a=" << side[0] << " b=" << side[1] << " c=" << side[2] << endl;
		}
		cout<< "周长答案：" << A_C << endl
			<< "输入周长：" << C << endl
			<< "面积答案：" << A_S << endl
			<< "输入面积：" << S << endl;
	}


	fin.close();
}

void mode::read2() {
	ifstream fin;
	fin.open(user, ios::in);
	if (!fin.is_open())
	{
		cout << "文件打开失败！" << endl;
		return;
	}
	string name;
	int Ranking, score_user;
	int type;
	int rw;
	float A_C, C, A_S, S;

	if (!getline(fin, name)) {
		cout << "无用户" << endl;
		return;
	}
	fin >> Ranking;
	fin >> score_user;
	while (fin >> type) {
		int side[3] = { 0 };
		fin >> rw;
		fin >> A_C;
		fin >> C;
		fin >> A_S;
		fin >> S;
		for (int i = 0;i < type;++i) {
			fin >> side[i];
		}
		if (rw == 0) {
			if (type == 1) {
				cout << "圆 R=" << side[0] << endl;
			}
			else if (type == 2) {
				cout << "方形 a=" << side[0] << " b=" << side[1] << endl;
			}
			else if (type == 3) {
				cout << "三角形 a=" << side[0] << " b=" << side[1] << " c=" << side[2] << endl;
			}
			cout << "周长答案：" << A_C << endl
				<< "输入周长：" << C << endl
				<< "面积答案：" << A_S << endl
				<< "输入面积：" << S << endl;
		}
		else if (rw == 2) {
			if (type == 1) {
				cout << "圆 R=" << side[0] << endl;
			}
			else if (type == 2) {
				cout << "方形 a=" << side[0] << " b=" << side[1] << endl;
			}
			else if (type == 3) {
				cout << "三角形 a=" << side[0] << " b=" << side[1] << " c=" << side[2] << endl;
			}
			cout << "周长答案：" << A_C << endl
				<< "输入周长：" << C << endl;
		}
		else if (rw == 1) {

			if (type == 1) {
				cout << "圆 R=" << side[0] << endl;
			}
			else if (type == 2) {
				cout << "方形 a=" << side[0] << " b=" << side[1] << endl;
			}
			else if (type == 3) {
				cout << "三角形 a=" << side[0] << " b=" << side[1] << " c=" << side[2] << endl;
			}
			cout << "面积答案：" << A_S << endl
				<< "输入面积：" << S << endl;
		}
		else {

		}
	}
	fin.close();
}

void mode::selector() {
	cout << "----------------------欢迎使用-------------------------" << endl;
//ghi:
	int x = user_name();
	if (x < 0) return;
	cout << "输入0（做题-最后给答案）" << endl
		<< "输入1（做题-一题一给）" << endl
		<< "输入2（查看过往历史）" << endl
		<< "输入3（查看错题）" << endl
		<< "输入4（重做历史题目）" << endl
		<< "输入5（重做本轮题目）" << endl
		<< "输入6（查看排名）" << endl
		<< "输入7（查看总排名）" << endl
		<< "输入8（删除账号）" << endl
		<< "输入9（结束）" << endl;
	while (1) {
		int n;
		cout << "请选择功能：";
		if (!(cin >> n)) {
			if (cin.eof()) break;
			cin.clear();
			string dummy;
			getline(cin, dummy);
			cout << "输入无效，请重新选择。" << endl;
			continue;
		}
		if (n == 9) {
			over();
			break;
		}
		if (n == 8) {
			delete_user();
			break;
		}
		switch (n) {
		case 0:
			mode1();
			cout << endl << endl;
			continue;
		case 1:
			mode2();
			cout << endl << endl;
			continue;
		case 2:
			read1();
			cout << endl << endl;
			continue;
		case 3:
			read2();
			cout << endl << endl;
			continue;
		case 4:
			rewrite1();
			cout << endl << endl;
			continue;
		case 5:
			rewrite2();
			cout << endl << endl;
			continue;
		case 6:
			ranking();
			cout << endl << endl;
			continue;
		case 7:
			overall_ranking();
			cout << endl << endl;
			continue;
		/*case 8:
			delete_user();
			banks.clear();
			re_banks.clear();
			Count = 0;
			score = 0;
			goto ghi;*/
		default:
			cout << "输入无效，请重新选择。" << endl;
			continue;
		}
	}

}

mode::~mode() {

}
