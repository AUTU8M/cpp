#include <bits/stdc++.h>
using namespace std;

int main() {

    int sum = 0;
    vector<int> nums = {1, 2, 3, 4};

    for (int &x : nums) { // directly making changes in nums vector

        sum = sum + x;
        x = sum;
    }

    for (int x : nums)
        cout << x << " ";
    return 0;
}
