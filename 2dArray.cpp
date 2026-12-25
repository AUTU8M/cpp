#include <bits/stdc++.h>
#include <vector>
using namespace std;

int main() {
    vector<vector<int>> accounts = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    for (vector<int> row : accounts) {
        for (int x : row) {
            cout << x << " ";
        }
        cout << endl;
    }

    return 0;
}
