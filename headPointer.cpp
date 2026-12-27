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

    // create a head pointer
    Node *head = &n1;

    // acess the first Node
    cout << head->data;
    cout << head->next;
    return 0;
}
