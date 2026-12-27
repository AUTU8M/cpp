#include <bits/stdc++.h>
using namespace std;

// function definition
int middleIndex(int nodecount) {
    int middle = nodecount / 2;
    return middle;
}

// the linkedlist

struct Node {
    int data;
    Node *index;
};

int main() {
    Node n1, n2, n3, n4, n5, n6;

    n1.data = 10;
    n2.data = 20;
    n3.data = 30;
    n4.data = 40;
    n5.data = 50;
    n6.data = 60;

    n1.index = &n2;
    n2.index = &n3;
    n3.index = &n4;
    n4.index = &n5;
    n5.index = &n6;
    n6.index = nullptr;

    Node *head = &n1;
    Node *current = head;

    // Write your algorithm here
    int nodecount = 0;

    while (current != nullptr) {
        current = current->index;
        nodecount++;
    }
    cout << "number of nodes:  " << nodecount << "\n";

    int mid = middleIndex(nodecount);
    current = head;

    for (int i = 0; i < mid; i++) {
        current = current->index;
    }
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->index;
    }

    return 0;
}
