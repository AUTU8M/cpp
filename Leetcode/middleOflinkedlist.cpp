#include <bits/stdc++.h>
using namespace std;

// function definition
int middlenextIndex(int nodecount) {
    int middle = nodecount / 2;
    return middle;
}

// the linkedlist leetcode

struct Node {
    int data;
    Node *nextIndex;
};
// anothe one
int main() {
    Node n1, n2, n3, n4, n5, n6;

    n1.data = 10;
    n2.data = 20;
    n3.data = 30;
    n4.data = 40;
    n5.data = 50;
    n6.data = 60;

    n1.nextIndex = &n2;
    n2.nextIndex = &n3;
    n3.nextIndex = &n4;
    n4.nextIndex = &n5;
    n5.nextIndex = &n6;
    n6.nextIndex = nullptr;

    Node *head = &n1;
    Node *current = head;

    int nodecount = 0;

    while (current != nullptr) {
        current = current->nextIndex;
        nodecount++;
    }
    cout << "node count is : " << nodecount;
    int midval = middlenextIndex(nodecount);
    cout << "\nmiddle element is : " << midval << endl;

    current = head;

    for (int i = 0; i < midval; i++) {
        current = current->nextIndex;
    }
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->nextIndex;
    }

    return 0;
}
