#include <cctype>
#include <vector>
using namespace std;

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