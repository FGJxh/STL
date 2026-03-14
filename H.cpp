#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <queue>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k, p;
    cin >> n >> k >> p;
    vector<int> sequence(p);
    vector<queue<int>> next_positions(n + 1);
    for (int i = 0; i < p; i++) {
        cin >> sequence[i];
        next_positions[sequence[i]].push(i);
    }
    for (int i = 1; i <= n; i++) {
        next_positions[i].push(p + 1);
    }
    set<pair<int, int>> floor_cars;
    map<int, int> car_on_floor;
    int operations = 0;
    for (int i = 0; i < p; i++) {
        int car = sequence[i];
        next_positions[car].pop();
        int next_use = next_positions[car].front();
        if (car_on_floor.count(car)) {
            floor_cars.erase({car_on_floor[car], car});
            floor_cars.insert({next_use, car});
            car_on_floor[car] = next_use;
            continue;
        }
        operations++;
        if (floor_cars.size() < k) {
            floor_cars.insert({next_use, car});
            car_on_floor[car] = next_use;
        } else {
            auto to_remove = *floor_cars.rbegin();
            floor_cars.erase(to_remove);
            car_on_floor.erase(to_remove.second);
            floor_cars.insert({next_use, car});
            car_on_floor[car] = next_use;
        }
    }
    cout << operations << endl;
    return 0;
}