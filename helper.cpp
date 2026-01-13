#include <iostream>
#include <string.h>
#include <vector>
#include <limits.h>
#include "headers/terminalHandler.h"

using namespace std;

pid_t fg_pid = -1; // track foreground

string HOME = "";

string trim(const string &s)
{
    string res;
    bool inSingle = false, inDouble = false;
    bool lastWasSpace = false;

    for (size_t i = 0; i < s.size(); i++)
    {
        char c = s[i];

        if (c == '\'' && !inDouble)
        {
            inSingle = !inSingle;
            res += c;
        }
        else if (c == '"' && !inSingle)
        {
            inDouble = !inDouble;
            res += c;
        }
        else if (isspace(c) && !inSingle && !inDouble)
        {
            if (!lastWasSpace && !res.empty())
            {
                res += ' ';
                lastWasSpace = true;
            }
        }
        else
        {
            res += c;
            lastWasSpace = false;
        }
    }

    // remove trailing space if added
    if (!res.empty() && res.back() == ' ')
        res.pop_back();

    return res;
}

vector<string> split(const string &s)
{
    vector<string> tokens;
    string current;
    bool inSingle = false, inDouble = false;

    for (size_t i = 0; i < s.size(); i++)
    {
        char c = s[i];

        if (c == '\'' && !inDouble)
        {
            current += c;
            inSingle = !inSingle;
        }
        else if (c == '"' && !inSingle)
        {
            current += c;
            inDouble = !inDouble;
        }
        else if (isspace(static_cast<unsigned char>(c)) && !inSingle && !inDouble)
        {
            if (!current.empty())
            {
                tokens.push_back(current);
                current.clear();
            }
        }
        else
        {
            current += c;
        }
    }

    if (!current.empty())
        tokens.push_back(current);

    return tokens;
}

void handleBackspace(int &col)
{
    unsigned short width = getTerminalWidth();

    if (col > 1)
    {
        cout << "\b \b" << flush;
        col--;
    }
    else
    {
        cout << "\x1b[A" << flush; // move up
        cout << "\x1b[" << width << "G" << flush; // goto last
        cout << " \b" << flush;
        cout << "\x1b[" << width << "G" << flush; // goto last
        col = width;
    }
}

string getCommonSubstr(vector<string> matches, string prefix)
{
    vector<string> sub;
    // Find last '/' to separate directory and file prefix
    size_t slashPos = prefix.find_last_of('/');
    string filePrefix;

    if (slashPos != string::npos)
        filePrefix = prefix.substr(slashPos + 1); // part after last '/'
    else
        filePrefix = prefix;

    for (auto m : matches)
        sub.push_back(m.substr(filePrefix.length()));

    string toPrint = "";
    int minLength = INT_MAX;
    for (auto s : sub)
        minLength = min(minLength, (int)s.length());
    
    for (int i = 0; i < minLength; i++)
    {
        for (size_t j = 0; j < sub.size() - 1; j++)
        {
            if (sub[j][i] != sub[j + 1][i])
                return toPrint;
        }
        toPrint += sub[0][i];
    }
    return toPrint;
}