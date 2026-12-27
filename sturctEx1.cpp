struct Node {
    int data;
    Node *next;
};

#include <bits/stdc++.h>
using namespace std;

int main() {

    Node n1, n2, n3;

    n1.data = 10;
    n2.data = 20;
    n3.data = 30;

    n1.next = &n2;
    n2.next = &n3;
    n3.next = nullptr;

    cout << n1.next->next->data;

    // new question
    n1.next->next->data = 50;

    cout << n1.data << " " << n2.data << " " << n3.data;

    return 0;
}
