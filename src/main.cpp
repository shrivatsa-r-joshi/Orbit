// orbit - shell
#include <iostream>

#include "execute_command.hpp"
#include "parse_line.hpp"
#include "read_line.hpp"
#include "prompt_head.hpp"
#include "autocomplete.hpp"
#include "shell_history.hpp"


using namespace std;

void orbit() {

	while(1) {
		display_prompt();
		string input = read_line();
		add_history(input);

		
		if(input == "exit") {
			cout << "Have a nice day!\n";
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