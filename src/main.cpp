// orbit - shell
#include <iostream>

#include "execute_command.hpp"
#include "parse_line.hpp"
#include "read_line.hpp"
#include "prompt_head.hpp"
#include "autocomplete.hpp"


using namespace std;

void orbit() {
	string input;

	while(1) {
		display_prompt();
		string input = read_line();

		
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