#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> nums = {1, 2, 3};
    vector<int> result;

    for (int i = 0; i < 2; i++) {

        for (int x : nums) {

            result.push_back(x);
        }
    }

    for (int x : result)
        cout << x << " ";

    return 0;
}
