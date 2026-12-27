#include <bits/stdc++.h>
using namespace std;

int main() {

    int a = 10;
    int b = 20;
    int c = 30;

    int *p = &a;
    cout << *p << endl;
    p = &b;
    cout << *p << endl;
    p = &c;
    cout << *p << endl;
    return 0;
}
