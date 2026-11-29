// orbit - shell
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <sys/types.h>
#include <cctype>
using namespace std;

string read_line() {
	string buffer;
	int c;

	while((c = cin.get()) != EOF && c != '\n' ) {
		buffer += static_cast<char>(c);

		if(buffer == "exit") {
			cout <<"Have a nice day!";
			break;
		}
	}


	return buffer;
}

vector<string> parse_line(const string& line) {
	vector<string> tokens;
	string current_token;
		
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current_token.empty()) {
                tokens.push_back(current_token);
                current_token.clear();
            }
        } else {
            current_token += ch;
        }
    }
	
    if (!current_token.empty()) {
        tokens.push_back(current_token);
    }

	return tokens;
}

void execute_command(const vector<string>& tokens) {
    if (tokens.empty()) {
        return;
    }

    vector<string> args_storage = tokens;
    vector<char*> args;
    args.reserve(args_storage.size() + 1);

    for (string& token : args_storage) {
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

void orbit() {
	string input;

	while(1) {
		cout << "> ";

		if(!getline(cin,input)) {
			break;
		}

		if (input == "exit") {
			cout << "Have a nice day!";
			break;
		}

		vector<string> tokens = parse_line(input);
		execute_command(tokens);

	}
}

int main() {

	orbit();
	return 0;

}
