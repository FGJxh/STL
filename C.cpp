#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
using namespace std;

struct Event {
    long long time;
    int aquarium;
    int population;
    bool operator>(const Event& other) const {
        return time > other.time;
    }
};
int main() {
    int n;
    cin >> n;
    vector<int> initial_population(n);
    for (int i = 0; i < n; i++) {
        cin >> initial_population[i];
    }
    priority_queue<Event, vector<Event>, greater<Event>> events;
    for (int i = 0; i < n; i++) {
        int pop = initial_population[i];
        int wait = max(1000 - pop, 1);
        events.push({wait, i, pop + 1});
    }
    int igor_position = 0;
    long long current_time = 0;
    while (!events.empty()) {
        Event next_event = events.top();
        events.pop();
        long long travel_time = abs(next_event.aquarium - igor_position);
        if (current_time + travel_time > next_event.time) {
            cout << next_event.time << endl;
            return 0;
        }
        current_time = next_event.time;
        igor_position = next_event.aquarium;
        int new_pop = next_event.population;
        int next_wait = max(1000 - new_pop, 1);
        events.push({current_time + next_wait, next_event.aquarium, new_pop + 1});
    }
    return 0;
}