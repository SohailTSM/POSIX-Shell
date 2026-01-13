#ifndef HISTORY_H
#define HISTORY_H

#include <string>
#include <vector>

using namespace std;

void getHistory(vector<string> &history);
void saveHistory(vector<string> &history);
void historyCommand(vector<string> &splittedCommands);

extern vector<string> history;

#endif