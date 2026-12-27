#include <bits/stdc++.h>
using namespace std;

struct Node {

    int data;
    Node *next;
};
int main() {

    Node O1, O2, O3;

    O1.data = 10;
    O2.data = 20;
    O3.data = 30;

    O1.next = &O2;
    O2.next = &O3;
    O3.next = nullptr;

    Node *head = &O1;

    Node *current = head;

    int i = 0;
    bool check = false;
    while (current != nullptr) {

        if (current->data == 50) {
            check = true;
            break;
        }
        current = current->next;
        i += 1;
    }
    if (check == true) {
        cout << "found at: " << i;
    } else
        cout << "Notfound" << i;
    return 0;
}
