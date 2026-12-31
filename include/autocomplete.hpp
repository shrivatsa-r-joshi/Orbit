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


vector<string> get_command_suggestions(const string& prefix) {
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