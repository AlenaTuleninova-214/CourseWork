#include "ProcessTimer.h"
#include <locale>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

int main() {
    setlocale(LC_ALL, "Rus");
    cout << "Введите имена приложений в формате name.exe через пробел:\n";

    string line;
    getline(cin, line);

    if (line.empty()) {
        cerr << "Строка пустая\n";
        return 1;
    }

    stringstream ss(line);
    vector<string> exeNames;
    string token;

    while (ss >> token)
        exeNames.push_back(token);

    if (exeNames.empty()) {
        cerr << "Не найдено ни одного имени\n";
        return 1;
    }

    ProcessTimer timer;
    return timer.runMany(exeNames);
}
