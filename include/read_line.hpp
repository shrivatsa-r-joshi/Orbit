#include <string>
#include <iostream>

using namespace std;

string read_line() {
	string buffer;
	int c;

	while((c = cin.get() != EOF && c != '\n')) {
		buffer += static_cast<char>(c);

		if (buffer == "exit") {
			cout << "Have a nice day!";
			break;
		}
	}
	return buffer;
}