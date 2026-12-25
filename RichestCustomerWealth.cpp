#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

int main() {

    vector<vector<int>> accounts = {
        {2, 8, 7},
        {7, 1, 3},
        {1, 9, 5}
    };

    int largest = 0;

    int customerIndex = -1;

    for (int i = 0; i < accounts.size(); i++) {
        int total = 0;
        for (int j = 0; j < accounts[i].size(); j++) {
            total = total + accounts[i][j];
        }

        if (total > largest) {

            largest = total;
            customerIndex = i;
        }
    }

    cout << "customer " << customerIndex << " is richest with total value of: " << largest << endl;
    return 0;
}
