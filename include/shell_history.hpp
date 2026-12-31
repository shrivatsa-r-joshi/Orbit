
#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

#define MAX_HISTORY 1000

vector<string> history;

void add_history(const string& command) {

    if (command.empty()) {
        return;
    }

    if (history.size() >= MAX_HISTORY) {
        return;
    }
    
    history.push_back(command);
}
