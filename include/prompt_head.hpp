
#pragma once

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits.h>
#include <string>
#include <unistd.h>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

#define RESET "\033[0m"
#define WHITE "\033[38;2;230;230;230m"
#define GREY  "\033[38;2;145;145;145m"


string get_prompt_head() {
  char cwd[PATH_MAX];
  if (getcwd(cwd, sizeof(cwd)) == nullptr) {
    return "orbit";
  }

  string path = cwd;
  
  // Replace home directory with ~
  const char *home = getenv("HOME");

  if (home != nullptr) {
    string home_path = home;
    if (path == home_path) {
      return "~";
    }
    if (path.find(home_path + "/") == 0) {
      return "~" + path.substr(home_path.length());
    }
  }
  return path;
}

string get_current_time() {
    auto now = chrono::system_clock::now();
    time_t current = chrono::system_clock::to_time_t(now);

    tm local{};
    localtime_r(&current, &local);

    stringstream ss;
    ss << put_time(&local, "%H:%M");

    return ss.str();
}

void display_prompt() {

    // Lambda (λ)
    cout << WHITE << "\u03BB ";

    cout << GREY << get_current_time() << " │ "
         << WHITE << get_prompt_head() << RESET;

    cout << WHITE << "> " << RESET;

    cout.flush();
}