#include "ProcessTimer.h"
#include <tlhelp32.h>
#include <iostream>
#include <cctype>
#include <chrono>
#include <map>
using namespace std;

string ProcessTimer::getFileName(const string& fullPath) {
    size_t pos = fullPath.find_last_of("\\/");
    if (pos == string::npos)
        return fullPath;
    return fullPath.substr(pos + 1);
}

string ProcessTimer::toLower(string s) {
    for (char& c : s)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

string ProcessTimer::HMS(double secondsFull) {
    long long full = static_cast<long long>(secondsFull + 0.5);
    long long hours = full / 3600;
    long long minutes = (full % 3600) / 60;
    long long seconds = full % 60;
    return to_string(hours) + " ч. " + to_string(minutes) + " мин. " + to_string(seconds) + " с.";
}

vector<DWORD> ProcessTimer::collectPids(const string& exePath) {
    vector<DWORD> result;
    string targetName = toLower(getFileName(exePath));

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return result;

    PROCESSENTRY32 pe{};
    pe.dwSize = sizeof(pe);

    if (!Process32First(snapshot, &pe)) {
        CloseHandle(snapshot);
        return result;
    }

    char pathBuf[MAX_PATH];

    do {
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
        if (process) {
            DWORD size = MAX_PATH;
            if (QueryFullProcessImageNameA(process, 0, pathBuf, &size)) {
                string fullPath(pathBuf);
                string fileName = toLower(getFileName(fullPath));

                if (fileName == targetName)
                    result.push_back(pe.th32ProcessID);
            }
            CloseHandle(process);
        }
    } while (Process32Next(snapshot, &pe));

    CloseHandle(snapshot);
    return result;
}

double ProcessTimer::getProcessTime(HANDLE hProc) {
    if (!hProc)
        return 0.0;

    DWORD wait = WaitForSingleObject(hProc, INFINITE);
    if (wait != WAIT_OBJECT_0)
        return 0.0;

    FILETIME ftCreate{}, ftExit{}, ftKernel{}, ftUser{};
    if (!GetProcessTimes(hProc, &ftCreate, &ftExit, &ftKernel, &ftUser))
        return 0.0;

    ULARGE_INTEGER c{}, e{};
    c.LowPart = ftCreate.dwLowDateTime;
    c.HighPart = ftCreate.dwHighDateTime;
    e.LowPart = ftExit.dwLowDateTime;
    e.HighPart = ftExit.dwHighDateTime;

    double seconds = (e.QuadPart - c.QuadPart) / 10000000.0;
    return seconds;
}

int ProcessTimer::run(const string& exePath) {
    vector<string> one{ exePath };
    return runMany(one);
}

int ProcessTimer::runMany(const vector<string>& exePaths) {
    map<string, vector<HANDLE>> exeToHandles;

    for (const string& exe : exePaths) {
        auto pids = collectPids(exe);
        string key = toLower(getFileName(exe));

        if (pids.empty()) {
            cout << "Для \"" << exe << "\" процессы не найдены\n";
        }
        else {
            cout << "Приложение обнаружено, мониторинг времени работы запущен\n";
            for (DWORD pid : pids) {
                HANDLE h = OpenProcess(
                    PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE,
                    FALSE, pid
                );
                if (h)
                    exeToHandles[key].push_back(h);
            }
        }
    }

    if (exeToHandles.empty()) {
        cout << "Ни одного из указанных приложений сейчас не запущено\n";
        return 0;
    }

    for (const auto& pair : exeToHandles) {
        const string& exeName = pair.first;
        const vector<HANDLE>& handles = pair.second;

        double maxSeconds = 0.0;
        bool anyMeasured = false;

        for (HANDLE hProc : handles) {
            double life = getProcessTime(hProc);
            CloseHandle(hProc);

            if (life > 0.0) {
                anyMeasured = true;
                if (life > maxSeconds)
                    maxSeconds = life;
            }
        }

        if (anyMeasured) {
            cout << "Приложение \"" << exeName << "\" работало ";
            cout << HMS(maxSeconds) << "\n";
        }
        else {
            cout << "Не удалось измерить время для приложения \"" << exeName << "\"\n";
        }
    }
    return 0;
}