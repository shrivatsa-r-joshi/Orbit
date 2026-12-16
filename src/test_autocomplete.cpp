
#include <iostream>
#include "/Users/shrivatsarjoshi/Developer/orbit/include/autocomplete.hpp"

using namespace std;

int main() {

    string prefix;

    cout << "Enter command prefix: ";
    cin >> prefix;

    vector<string> suggestions = get_command_suggestions(prefix);

    cout << "\nSuggestions:\n";

    for (const auto& command : suggestions) {
        cout << command << '\n';
    }

    return 0;
}
