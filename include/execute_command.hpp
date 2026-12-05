#ifndef BUILTINS_HPP
#define BUILTINS_HPP

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <cerrno>
#include <sys/types.h>
#include <unistd.h>
#include <vector>
using namespace std;

void execute_command(const vector<string> &tokens) {
  if (tokens.empty()) {
    return;
  }

  if (tokens[0] == "cd") {
      if (tokens.size() == 1) {
          const char *home = getenv("HOME");
  
          if (home == nullptr) {
              cerr << "orbit: HOME not set\n";
              return;
          }
  
          if (chdir(home) != 0) {
              perror("orbit: cd");
          }
  
          return;
      }
  
      if (chdir(tokens[1].c_str()) != 0) {
          perror("orbit: cd");
      }
  
      return;
  }

  vector<string> args_storage = tokens;
  vector<char *> args;
  args.reserve(args_storage.size() + 1);

  for (string &token : args_storage) {
    args.push_back(token.data());
  }
  args.push_back(nullptr);

  pid_t pid = fork();

  if (pid == -1) {
    perror("orbit: fork");
    return;
  }

  else if (pid == 0) {
    execvp(args[0], args.data());
    perror("orbit: execvp");
    _exit(127);
  } else {
    int status;
    while (waitpid(pid, &status, 0) == -1) {
      if (errno != EINTR) {
        perror("orbit: waitpid");
        break;
      }
    }
  }
}

#endif