#include <bits/stdc++.h>
using namespace std;

int main() {

    vector<vector<int>> nums = {
        {2, 5, 8},
        {1, 7, 4},
        {9, 3, 6}
    };

    // sum of the array
    for (vector<int> row : nums) {
        int sum = 0;

        for (int x : row) {

            sum = sum + x;
        }
        cout << sum << endl;
    }
}
