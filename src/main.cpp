// orbit - shell
#include <iostream>

#include "execute_command.hpp"
#include "parse_line.hpp"
#include "read_line.hpp"
#include "prompt_head.hpp"


using namespace std;

void orbit() {
	string input;

	while(1) {
		display_prompt();

		if(!getline(cin,input)) {
			break;
		}

		
		if(input == "exit") {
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