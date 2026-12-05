
#pragma once

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits.h>
#include <string>
#include <unistd.h>

using namespace std;

#define RESET "\033[0m"
#define SAGE "\033[38;2;163;190;140m"
#define BLUE "\033[38;2;129;161;193m"
#define GREY "\033[38;2;127;135;146m"
#define FOLDER_ICON "󰉋 "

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

void display_prompt() {

  cout << SAGE << FOLDER_ICON << get_prompt_head() << RESET << "\n";

  cout << SAGE << "╰─" << BLUE << "❯ " << RESET;

  cout.flush();
}
