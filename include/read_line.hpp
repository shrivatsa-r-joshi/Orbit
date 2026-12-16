#ifndef READ_LINE_HPP
#define READ_LINE_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <iomanip>
#include <string>
#include <iostream>
#include <termios.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <vector>

#include "autocomplete.hpp"
#include "prompt_head.hpp"

using namespace std;

class TerminalGuard {
	private:
		struct termios original;
		bool active = false;
	public:
		TerminalGuard() {
			if (tcgetattr(STDIN_FILENO, &original) == -1) {
				perror("tcgetattr");
				return;
			}

			struct termios raw = original;
			raw.c_lflag &= ~(ICANON | ECHO);

			raw.c_cc[VMIN] = 1;
			raw.c_cc[VTIME] = 0;

			if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1) {
				perror("tcsetattr");
				return;
			}

			active = true;
		}

		~TerminalGuard() {
			if (active) {
				tcsetattr(STDIN_FILENO, TCSANOW, &original);
			}
		}
};

void display_suggestions(
	const vector<string>& suggestions,
	int selectedIndex,
	int terminal_width
) {
	size_t max_length = 0;
	const size_t spacing = 4;

	for (const auto& suggestion : suggestions) {
		max_length = max(max_length, suggestion.length());
	}

	const size_t column_width = max_length + spacing;
	const int columns = max(1, terminal_width / static_cast<int>(column_width));
	const int rows = static_cast<int>(
		(suggestions.size() + static_cast<size_t>(columns) - 1) /
		static_cast<size_t>(columns)
	);

	for (int row = 0; row < rows; row++) {
		for (int column = 0; column < columns; column++) {
			const int index = row * columns + column;

			if (index >= static_cast<int>(suggestions.size())) {
				break;
			}

			if (index == selectedIndex) {
				cout << "\033[7m";
			}

			cout << left << setw(static_cast<int>(column_width))
			     << suggestions[index];

			if (index == selectedIndex) {
				cout << "\033[0m";
			}
		}
		cout << '\n';
	}
}

string read_line() {
	TerminalGuard guard;
	vector<string> suggestions;
	struct winsize w{};
	int selectedIndex = -1;
	bool isCompleting = false;
	string originalPrefix;

	char c;
	string buffer;
	ssize_t bytes_read;

	while ((bytes_read = read(STDIN_FILENO, &c, 1)) == 1) {
		if (c == '\n' || c == '\r') {
			if (isCompleting && selectedIndex >= 0) {
				buffer = suggestions[selectedIndex];
			}
			cout << '\n';
			break;
		}

		else if (static_cast<int>(c) == 127 || static_cast<int>(c) == 8) {
			if (!buffer.empty()) {
				buffer.pop_back();
				cout << "\b \b" << flush;
			}

			// Editing the input invalidates the previous completion list.
			isCompleting = false;
			suggestions.clear();
			selectedIndex = -1;
			continue;
		}

		else if (c == '\t') {
			if (!isCompleting) {
				originalPrefix = buffer;
				suggestions = get_command_suggestions(originalPrefix);

				if (suggestions.empty()) {
					continue;
				}

				if (suggestions.size() == 1) {
					// The prefix is already on screen, so print only the missing suffix.
					const string remaining = suggestions[0].substr(originalPrefix.length());
					buffer = suggestions[0];
					cout << remaining << flush;
					buffer += ' ';
					suggestions.clear();
					selectedIndex = -1;
				}
				else {
					selectedIndex = -1;
					isCompleting = true;

					if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
						perror("ioctl");
						isCompleting = false;
						suggestions.clear();
						continue;
					}

					const int terminal_width = (w.ws_col > 0) ? w.ws_col : 80;

					// Move below the typed line, show choices, then restore the prompt.
					cout << '\n';
					display_suggestions(suggestions, -1, terminal_width);
					display_prompt();
					cout << originalPrefix << flush;
				}
			}
			else {
				selectedIndex = (selectedIndex + 1) % static_cast<int>(suggestions.size());
				buffer = suggestions[selectedIndex];

				if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
					perror("ioctl");
					continue;
				}

				const int terminal_width = (w.ws_col > 0) ? w.ws_col : 80;

				// Calculate how many suggestion rows were printed so we can return to them.
				size_t max_length = 0;
				for (const auto& suggestion : suggestions) {
					max_length = max(max_length, suggestion.length());
				}

				const size_t column_width = max_length + 4;
				const int columns = max(1, terminal_width / static_cast<int>(column_width));
				const int rows = static_cast<int>(
					(suggestions.size() + static_cast<size_t>(columns) - 1) /
					static_cast<size_t>(columns)
				);

				// Cursor is on the prompt line. Move to the first suggestion row.
				cout << "\033[" << rows << "A\r";
				display_suggestions(suggestions, selectedIndex, terminal_width);

				// display_suggestions ends on the prompt row; clear and redraw it.
				cout << "\033[2K";
				display_prompt();
				cout << buffer << flush;
			}
		}

		else if (c != '\0') {
			buffer += c;
			isCompleting = false;
			suggestions.clear();
			selectedIndex = -1;
			cout << c << flush;
		}
	}
	if (bytes_read == -1) {
		perror("read");
	}
	return buffer;
}
#endif
