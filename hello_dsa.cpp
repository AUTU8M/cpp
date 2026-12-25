#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> nums = {2, 7, 11, 15};
    int target = 9;
    unordered_map<int, int> seen;
    optional<pair<int, int>> ans;

    for (int i = 0; i < (int)nums.size(); ++i) {
        int need = target - nums[i];
        if (auto it = seen.find(need); it != seen.end()) {
            ans = {it->second, i};
            break;
        }
        seen[nums[i]] = i;
    }

    if (ans.has_value()) {
        auto [i, j] = *ans;
        cout << "Indices: " << i << ", " << j << '\n';
    }
    return 0;
}
