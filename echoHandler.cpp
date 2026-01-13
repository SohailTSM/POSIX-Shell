#include <iostream>
#include <string.h>
#include <vector>

using namespace std;

void echo(string &command)
{
    string res = "";
    command.erase(0, 5);
    cout << command << flush << endl;
}