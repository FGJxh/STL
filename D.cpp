#include <iostream>
#include <set>
#include <map>
#include <string>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n, m, k;
    cin >> n >> m >> k;
    map<long long, set<long long>> num_to_sets;
    map<long long, set<long long>> set_to_nums;
    for (long long i = 0; i < k; ++i) {
        string cmd;
        cin >> cmd;
        if (cmd == "ADD") {
            long long e, s;
            cin >> e >> s;
            num_to_sets[e].insert(s);
            set_to_nums[s].insert(e);
        } else if (cmd == "DELETE") {
            long long e, s;
            cin >> e >> s;
            num_to_sets[e].erase(s);
            if (num_to_sets[e].empty()) num_to_sets.erase(e);
            set_to_nums[s].erase(e);
            if (set_to_nums[s].empty()) set_to_nums.erase(s);
        } else if (cmd == "CLEAR") {
            long long s;
            cin >> s;
            if (set_to_nums.count(s)) {
                for (auto e : set_to_nums[s]) {
                    num_to_sets[e].erase(s);
                    if (num_to_sets[e].empty()) num_to_sets.erase(e);
                }
                set_to_nums.erase(s);
            }
        } else if (cmd == "LISTSET") {
            long long s;
            cin >> s;
            if (set_to_nums.count(s)) {
                for (auto it = set_to_nums[s].begin(); it != set_to_nums[s].end(); ++it) {
                    if (it != set_to_nums[s].begin()) cout << " ";
                    cout << *it;
                }
                cout << "\n";
            } else {
                cout << "-1\n";
            }
        } else if (cmd == "LISTSETSOF") {
            long long e;
            cin >> e;
            if (num_to_sets.count(e)) {
                for (auto it = num_to_sets[e].begin(); it != num_to_sets[e].end(); ++it) {
                    if (it != num_to_sets[e].begin()) cout << " ";
                    cout << *it;
                }
                cout << "\n";
            } else {
                cout << "-1\n";
            }
        }
    }
    return 0;
}