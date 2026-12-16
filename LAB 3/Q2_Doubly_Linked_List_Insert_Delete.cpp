#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *prev, *next;
    Node(int x) : data(x), prev(nullptr), next(nullptr) {}
};

int length(Node *head) {
    int n = 0;
    for (Node *p = head; p; p = p->next) n++;
    return n;
}

void insertAt(Node *&head, int x, int pos) {
    int n = length(head);
    if (pos < 1 || pos > n + 1) {
        cout << "Invalid position.\n";
        return;
    }
    Node *nw = new Node(x);
    if (pos == 1) {
        nw->next = head;
        if (head) head->prev = nw;
        head = nw;
        return;
    }
    Node *p = head;
    for (int i = 1; i < pos - 1; i++) p = p->next;
    nw->next = p->next;
    nw->prev = p;
    if (p->next) p->next->prev = nw;
    p->next = nw;
}

void deleteAt(Node *&head, int pos) {
    int n = length(head);
    if (pos < 1 || pos > n) {
        cout << "Invalid position.\n";
        return;
    }
    Node *p = head;
    for (int i = 1; i < pos; i++) p = p->next;
    if (p->prev) p->prev->next = p->next;
    else head = p->next;
    if (p->next) p->next->prev = p->prev;
    delete p;
}

void display(Node *head) {
    if (!head) { cout << "List is empty.\n"; return; }
    cout << "NULL <-> ";
    for (Node *p = head; p; p = p->next) cout << p->data << " <-> ";
    cout << "NULL\n";
}

void freeList(Node *&head) {
    while (head) {
        Node *tmp = head;
        head = head->next;
        delete tmp;
    }
}

int main() {
    Node *head = nullptr;
    int n;
    cout << "Enter initial number of nodes: ";
    cin >> n;
    cout << "Enter " << n << " values:\n";
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        insertAt(head, x, i);
    }

    int ch;
    do {
        cout << "\n1. Insert at position\n2. Delete at position\n3. Display\n0. Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            int x, pos;
            cout << "Enter value and 1-based position: ";
            cin >> x >> pos;
            insertAt(head, x, pos);
            display(head);
        } else if (ch == 2) {
            int pos;
            cout << "Enter 1-based position to delete: ";
            cin >> pos;
            deleteAt(head, pos);
            display(head);
        } else if (ch == 3) {
            display(head);
        } else if (ch != 0) {
            cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    freeList(head);
    return 0;
}
