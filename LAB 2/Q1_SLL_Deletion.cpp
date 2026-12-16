#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *next;
    Node(int x) : data(x), next(nullptr) {}
};

void insertEnd(Node *&head, int x) {
    Node *nw = new Node(x);
    if (!head) { head = nw; return; }
    Node *p = head;
    while (p->next) p = p->next;
    p->next = nw;
}

void display(Node *head) {
    if (!head) { cout << "List is empty.\n"; return; }
    for (Node *p = head; p; p = p->next) cout << p->data << " -> ";
    cout << "NULL\n";
}

void deleteBeginning(Node *&head) {
    if (!head) { cout << "List is empty; nothing to delete.\n"; return; }
    Node *tmp = head;
    head = head->next;
    cout << "Deleted: " << tmp->data << "\n";
    delete tmp;
}

void deleteEnd(Node *&head) {
    if (!head) { cout << "List is empty; nothing to delete.\n"; return; }
    if (!head->next) { cout << "Deleted: " << head->data << "\n"; delete head; head = nullptr; return; }
    Node *p = head;
    while (p->next->next) p = p->next;
    Node *tmp = p->next;
    cout << "Deleted: " << tmp->data << "\n";
    p->next = nullptr;
    delete tmp;
}

// Delete the node immediately before the first node containing NUM.
void deleteBefore(Node *&head, int num) {
    if (!head || !head->next) {
        cout << "No node exists before the requested node.\n";
        return;
    }
    if (head->data == num) {
        cout << "The first node has no predecessor.\n";
        return;
    }
    if (head->next->data == num) {
        Node *tmp = head;
        head = head->next;
        cout << "Deleted node before " << num << ": " << tmp->data << "\n";
        delete tmp;
        return;
    }
    Node *prevPrev = head;
    Node *prev = head->next;
    Node *cur = prev->next;
    while (cur && cur->data != num) {
        prevPrev = prev;
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        cout << "Value " << num << " not found.\n";
        return;
    }
    prevPrev->next = cur;
    cout << "Deleted node before " << num << ": " << prev->data << "\n";
    delete prev;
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
    cout << "Enter number of nodes: ";
    cin >> n;
    cout << "Enter node values: ";
    for (int i = 0; i < n; i++) {
        int x; cin >> x; insertEnd(head, x);
    }

    int ch;
    do {
        cout << "\n--- SLL Deletion ---\n"
             << "1. Delete from beginning\n"
             << "2. Delete from end\n"
             << "3. Delete node before a given value NUM\n"
             << "4. Display list\n0. Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) deleteBeginning(head);
        else if (ch == 2) deleteEnd(head);
        else if (ch == 3) {
            int num; cout << "Enter NUM: "; cin >> num;
            deleteBefore(head, num);
        } else if (ch == 4) display(head);
        else if (ch != 0) cout << "Invalid choice.\n";
        if (ch >= 1 && ch <= 3) display(head);
    } while (ch != 0);

    freeList(head);
    return 0;
}
