#ifndef HELPER_H
#define HELPER_H

#include <string>
#include <vector>

using namespace std;

extern pid_t fg_pid;
extern string HOME;

string trim(const string &s);
vector<string> split(const string &s);
void handleBackspace(int &col);
string getCommonSubstr(vector<string> matches, string prefix);

#endif