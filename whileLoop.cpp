#include <bits/stdc++.h>
using namespace std;

int main() {

    int num = 100;
    int count = 0;

    while (num != 0) {
        num = num / 2;
        count++;
        cout << num << " ";
    }
    cout << endl << "total steps " << count;
    return 0;
}
