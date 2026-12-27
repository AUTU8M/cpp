#include <bits/stdc++.h>
using namespace std;

int main() {
    int num = 10;

    int *a = &num;

    cout << a;
    cout << endl << &num;
    cout << endl << *a;

    return 0;
}
