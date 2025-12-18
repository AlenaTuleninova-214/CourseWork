#pragma once

#include <windows.h>
#include <string>
#include <vector>
using namespace std;

class ProcessTimer {
public:
    int run(const string& exePath);
    int runMany(const vector<string>& exePaths);
    string getFileName(const string& fullPath);
    string toLower(string s);
    string HMS(double secondsFull);

private:
    vector<DWORD> collectPids(const string& exePath);
    double getProcessTime(HANDLE hProc);
};
