#include <bits/stdc++.h>
#include <string>
using namespace std;

int main() {
    vector<int> nums = {12, 25, 7, 40, 100};
    vector<string> words;
    for (int x : nums) {
        words.push_back(to_string(x));
    }
    for (const string &x : words) {
        cout << x << ", ";
    }
    return 0;
}
