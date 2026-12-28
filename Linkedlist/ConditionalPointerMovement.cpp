#include <bits/stdc++.h>
#include <cstdint>
using namespace std;

int main() {
    vector<int> nums = {10, 20, 30, 40, 50};

    int read = 0;
    int write = 0;

    while (read < nums.size()) {
        if (nums[read] > 25) {
            nums[write] = nums[read];
            write++;
        }
        read++;
    }

    return 0;
}
