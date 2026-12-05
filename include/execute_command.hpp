#include <unistd.h>
#include <sys/types.h>
#include <cctype>
#include <vector>
#include <string>
using namespace std;

void execute_command(const vector<string>& tokens) {
    if (tokens.empty()) {
        return;
    }

    vector<string> args_storage = tokens;
    vector<char*> args;
    args.reserve(args_storage.size() + 1);

    for (string& token : args_storage) {
        args.push_back(&token[0]);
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
    }
    else {
        int status;
        while (waitpid(pid, &status, 0) == -1) {
            if (errno != EINTR) {
                perror("orbit: waitpid");
                break;
            }
        }
    }
}