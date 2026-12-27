#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *next;
};

int main() {

    Node n1, n2, n3;

    n1.data = 10;
    n2.data = 20;
    n3.data = 30;

    n1.next = &n2;
    n2.next = &n3;
    n3.next = nullptr;

    Node *head = &n1;
    Node *current = head;
    int x;
    cout << "enter the element you want to search : ";
    cin >> x;
    bool check = false;
    while (current != nullptr) {
        if (current->data == x) {
            check = true;
            break;
        }
        current = current->next;
    }
    if (check == true) {
        cout << "found";
    } else
        cout << "notfound";
    return 0;
}
