#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> nums = {5, 10, 15, 20, 25};

    int read = 2;
    int write = 0;

    nums[write] = nums[read];

    read++;
    write++;

    nums[write] = nums[read];
    return 0;
}
