#include <iostream>
#include <vector>
#include <map>
#include <set>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    map<int, int> free_start_to_size;
    map<int, set<int>> size_to_starts;
    free_start_to_size[1] = N;
    size_to_starts[N].insert(1);
    vector<pair<int, int>> allocated(M, {-1, -1});
    for (int i = 0; i < M; i++) {
        int query;
        cin >> query;
        if (query > 0) {
            int K = query;
            auto it = size_to_starts.lower_bound(K);
            if (it == size_to_starts.end()) {
                allocated[i] = {-1, -1};
                cout << -1 << "\n";
                continue;
            }
            int block_size = it->first;
            int block_start = *(it->second.begin());
            it->second.erase(block_start);
            if (it->second.empty()) {
                size_to_starts.erase(it);
            }
            free_start_to_size.erase(block_start);
            int allocated_start = block_start;
            int allocated_size = K;
            allocated[i] = {allocated_start, allocated_size};
            int remaining = block_size - K;
            if (remaining > 0) {
                int new_start = block_start + K;
                free_start_to_size[new_start] = remaining;
                size_to_starts[remaining].insert(new_start);
            }
            cout << allocated_start << "\n";
        } else {
            int T = -query;
            T--;
            if (allocated[T].first == -1) {
                continue;
            }
            int block_start = allocated[T].first;
            int block_size = allocated[T].second;
            allocated[T] = {-1, -1};
            int new_start = block_start;
            int new_size = block_size;
            auto right_it = free_start_to_size.upper_bound(block_start);
            if (right_it != free_start_to_size.end()) {
                int right_start = right_it->first;
                int right_size = right_it->second;
                if (block_start + block_size == right_start) {
                    new_size += right_size;
                    size_to_starts[right_size].erase(right_start);
                    if (size_to_starts[right_size].empty()) {
                        size_to_starts.erase(right_size);
                    }
                    free_start_to_size.erase(right_start);
                }
            }
            auto left_it = free_start_to_size.lower_bound(block_start);
            if (left_it != free_start_to_size.begin()) {
                left_it--;
                int left_start = left_it->first;
                int left_size = left_it->second;
                if (left_start + left_size == block_start) {
                    new_start = left_start;
                    new_size += left_size;
                    size_to_starts[left_size].erase(left_start);
                    if (size_to_starts[left_size].empty()) {
                        size_to_starts.erase(left_size);
                    }
                    free_start_to_size.erase(left_start);
                }
            }
            free_start_to_size[new_start] = new_size;
            size_to_starts[new_size].insert(new_start);
        }
    }
    return 0;
}