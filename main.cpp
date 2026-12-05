// orbit - shell
#include <iostream>
#include "include/execute_command.hpp"
#include "include/parse_line.hpp"
#include "include/read_line.hpp"


using namespace std;

void orbit() {
	string input;

	while(1) {
		cout << "orbit> ";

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