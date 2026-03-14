#include <iostream>
#include <map>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<string , string> sinonyms;
    string line , key;
    for (int i = 0; i < n; i++) {
        cin >> key >> line;
        sinonyms[key] = line;
        sinonyms[line] = key;
    }
    string last_word;
    cin >> last_word;
    cout << sinonyms[last_word];
    return 0;
}