#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> nums = {2, 3, 6, 9, 12, 15, 18, 20, 24};

    int count = 0;
    for (int x : nums) {
        if (x % 2 == 0 && x % 3 == 0) {
            cout << " N: " << x << endl;

            count += 1;
        }
    }

    cout << " total nums are : " << count;

    return 0;
}
