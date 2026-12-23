// 
// #include <iostream>
// #include "/Users/shrivatsarjoshi/Developer/orbit/include/autocomplete.hpp"
// 
// using namespace std;
// 
// int main() {
// 
//     string prefix;
// 
//     cout << "Enter command prefix: ";
//     cin >> prefix;
// 
//     vector<string> suggestions = get_command_suggestions(prefix);
// 
//     cout << "\nSuggestions:\n";
// 
//     for (const auto& command : suggestions) {
//         cout << command << '\n';
//     }
// 
//     return 0;
// }



else if (c == '\t') {
			if (!isCompleting) {
				originalPrefix = buffer;
				suggestions = get_command_suggestions(originalPrefix);

				if (suggestions.empty()) {
					continue;
				}

				if (suggestions.size() == 1) {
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

					cout << '\n';
					display_suggestions(suggestions, selectedIndex, terminal_width);
					display_prompt();
					cout << originalPrefix << flush;
				}
			}
			else {
				selectedIndex = (selectedIndex + 1) % static_cast<int>(suggestions.size());
				buffer = suggestions[selectedIndex];

				if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
					perror("ioctl");
					isCompleting = false;
					suggestions.clear();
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

				cout << "\033[";

				cout << "\033[" << rows + 1 << "A\r" ; //Pressing tab executes this line
				display_suggestions(suggestions, selectedIndex, terminal_width);

				cout << "\033[2K";
				display_prompt();
				cout << buffer << flush;
			}
		}
