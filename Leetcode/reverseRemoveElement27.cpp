#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> nums = {4, 1, 4, 2, 3, 4};
    int val = 4;

    int left = 0;
    int right = nums.size() - 1;
    while (left <= right) {
        if (nums[left] != val) {
            left++;
        } else if (nums[right] == val) {
            right--;
        } else {
            nums[left] = nums[right];
            left++;
            right--;
        }
    }

    for (int x = 0; x < left; x++) {
        cout << nums[x] << " ";
    }

    return 0;
}
