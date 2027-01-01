#pragma once

#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <string>
#include <system_error>
#include <unistd.h>
#include <vector>
#include <filesystem>


using namespace std;
namespace fs = std::filesystem;


inline vector<string> get_command_suggestions(const string& prefix) {
	vector<string> suggestions;
	error_code ec;
	if (prefix.empty()) {
		return suggestions;
	}
	const char* path = getenv("PATH");

	if(path == nullptr) {
		return suggestions;
	}

	stringstream ss(path);
	string directory;

	while(getline(ss,directory,':')) {
		for(const auto& entry: fs::directory_iterator(directory,ec)) {
			string filename = entry.path().filename().string();
			if(ec) continue;
			if (filename.compare(0,prefix.length(),prefix)) {
				continue;
			} 
			fs::path full_path = entry.path();
			if(access(full_path.c_str(), X_OK) == 0 && fs::is_regular_file(full_path)) {
				suggestions.push_back(filename);
			}
		}
	}
	sort(suggestions.begin(), suggestions.end());
	suggestions.erase(unique(suggestions.begin(), suggestions.end()), suggestions.end());
	
	return suggestions;
}


inline vector<string> get_path_suggestions(const string& input) {
    vector<string> suggestions;

    string lookup_input = input;

    // Expand home directory for filesystem lookup
    if (lookup_input == "~" || lookup_input.rfind("~/", 0) == 0) {
        const char* home = getenv("HOME");
        if (!home) return suggestions;

        if (lookup_input == "~")
            lookup_input = string(home) + "/";
        else
            lookup_input = string(home) + lookup_input.substr(1);
    }

    fs::path typed_path(lookup_input);
    fs::path parent = typed_path.parent_path();
    string prefix = typed_path.filename().string();

    if (!input.empty() && input.back() == '/') {
        parent = typed_path;
        prefix.clear();
    }
    else if (parent.empty()) {
        parent = ".";
    }

    error_code ec;

    fs::directory_iterator it(
        parent,
        fs::directory_options::skip_permission_denied,
        ec
    );

    if (ec) return suggestions;

    for (const auto& entry : it) {
        string name = entry.path().filename().string();

        if (name.compare(0, prefix.size(), prefix) != 0)
            continue;

        error_code type_ec;
        bool is_dir = entry.is_directory(type_ec);

        if (type_ec) continue;

        string suggestion;

        if (!input.empty() && input.back() == '/') {
            suggestion = input + name;
        }
        else {
            size_t slash = input.find_last_of('/');

            if (slash == string::npos)
                suggestion = name;
            else
                suggestion = input.substr(0, slash + 1) + name;
        }

        if (is_dir)
            suggestion += "/";

        suggestions.push_back(suggestion);
    }

    sort(suggestions.begin(), suggestions.end());

    return suggestions;
}