#include <bits/stdc++.h>
using namespace std;

struct Box {

    int value;
    Box *next;
};

int main() {

    Box b1;
    Box b2;

    b1.value = 10;
    b2.value = 20;

    b1.next = &b2;
    b2.next = nullptr;

    cout << b1.next->value;
    cout << (*b1.next).value;

    return 0;
}
