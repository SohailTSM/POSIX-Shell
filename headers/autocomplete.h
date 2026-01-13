#ifndef AUTOCOMPLETE_H
#define AUTOCOMPLETE_H

#include <string>
#include <vector>

using namespace std;

vector<string> autocompleteCommands(string prefix);
vector<string> autocompleteFiles(string prefix);

#endif