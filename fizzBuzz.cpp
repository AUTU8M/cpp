#include <bits/stdc++.h>
#include <string>
#include <vector>
using namespace std;

int main() {
    int num = 16;

    vector<string> answer;
    for (int i = 1; i <= num; i++) {
        if (i % 3 == 0 && i % 5 == 0) {
            answer.push_back("FizzBuzz");
        } else if (i % 3 == 0) {

            answer.push_back("Fizz");
        } else if (i % 5 == 0) {
            answer.push_back("Buzz");

            for (const string &x : answer) {
                cout << x << " ";
            }
            return 0;
        }
    }
}
