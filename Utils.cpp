#include "Utils.h"
#include <sstream>
#include <algorithm>
#include <iostream>

using namespace std;

namespace Utils {

    string trim(const string& str) {
        size_t first = str.find_first_not_of(' ');
        if (string::npos == first) return str;
        size_t last = str.find_last_not_of(' ');
        return str.substr(first, (last - first + 1));
    }

    string toUpper(const string& str) {
        string result = str;
        transform(result.begin(), result.end(), result.begin(), ::toupper);
        return result;
    }

    vector<string> split(const string& str, char delimiter) {
        vector<string> tokens;
        string token;
        istringstream tokenStream(str);
        while (getline(tokenStream, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }

    void pause() {
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
}