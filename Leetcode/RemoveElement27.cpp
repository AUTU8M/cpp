#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> nums = {4, 1, 4, 2, 3, 4};
    int val = 4;

    int read = 0;
    int write = 0;

    while (read < nums.size()) {

        if (nums[read] != val) {

            nums[write] = nums[read];
            write++;
        }
        read++;
    }

    cout << write << endl;
    for (int i = 0; i < write; i++) {
        cout << nums[i] << " ";
    }
    return 0;
}
