#ifndef READ_LINE_HPP
#define READ_LINE_HPP

#include <cstdio>
#include <string>
#include <iostream>
#include <system_error>
#include <termios.h>
#include <unistd.h>

using namespace std;

class TerminalGuard {
	private:
		struct termios original ;
		bool active = false;
	public:
		TerminalGuard() {
			if (tcgetattr(STDIN_FILENO, &original) == -1) {
				perror("tcgetattr");
				return;
			}
		
	
		struct termios raw = original ;
		raw.c_lflag &= ~(ICANON | ECHO);
	
		raw.c_cc[VMIN]  = 1;
		raw.c_cc[VTIME] = 0;
		
		if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1) {
            perror("tcsetattr");
            return;
        }
		
        active = true;
		}
		~TerminalGuard() {
			if(active) {
				tcsetattr(STDIN_FILENO, TCSANOW, &original);		
			}
		}
};

string read_line() {
	TerminalGuard guard;
	
	char c;
	read(STDIN_FILENO,&c, 1);
	string buffer;

	return buffer;
}


#endif