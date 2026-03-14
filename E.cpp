#include <iostream>
#include <map>
#include <vector>
#include <string>
using namespace std;

map<char, char> letter_to_digit = {
    {'a', '2'}, {'b', '2'}, {'c', '2'},
    {'d', '3'}, {'e', '3'}, {'f', '3'},
    {'g', '4'}, {'h', '4'}, {'i', '4'},
    {'j', '5'}, {'k', '5'}, {'l', '5'},
    {'m', '6'}, {'n', '6'}, {'o', '6'},
    {'p', '7'}, {'q', '7'}, {'r', '7'}, {'s', '7'},
    {'t', '8'}, {'u', '8'}, {'v', '8'},
    {'w', '9'}, {'x', '9'}, {'y', '9'}, {'z', '9'}
};
string word_to_digits(const string& word) {
    string result;
    for (char c : word) {
        result += letter_to_digit[c];
    }
    return result;
}
int main() {
    int n, m;
    cin >> n;
    map<string, vector<string>> dict_map;
    map<string, vector<string>> prefix_map;
    for (int i = 0; i < n; i++) {
        string word;
        cin >> word;
        string digits = word_to_digits(word);
        dict_map[digits].push_back(word);
        string prefix = "";
        for (char digit : digits) {
            prefix += digit;
            prefix_map[prefix].push_back(word);
        }
    }
    cin >> m;
    vector<int> commands(m);
    for (int i = 0; i < m; i++) {
        cin >> commands[i];
    }
    string result = "";
    string current_digits = "";
    for (int cmd : commands) {
        if (cmd == 1) {
            if (current_digits.empty()) {
                continue;
            }
            if (dict_map.count(current_digits) && !dict_map[current_digits].empty()) {
                result += dict_map[current_digits][0] + " ";
            } else {
                if (!result.empty()) {
                    size_t pos = result.find_last_of(' ');
                    if (pos != string::npos) {
                        result = result.substr(0, pos + 1);
                    } else {
                        result = "";
                    }
                }
            }
            current_digits = "";
        } else {
            current_digits += char('0' + cmd);
            if (prefix_map.count(current_digits) && prefix_map[current_digits].size() == 1) {
                result += prefix_map[current_digits][0] + " ";
                current_digits = "";
            }
        }
    }
    cout << result;
    return 0;
}