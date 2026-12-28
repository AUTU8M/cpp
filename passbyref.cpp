#include <bits/stdc++.h>
using namespace std;

void change(vector<int> nums) {
    nums[0] = 99;
}

int main() {
    vector<int> nums = {10, 20, 30};

    change(nums);

    cout << nums[0];

    return 0;
}
