#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int x) : data(x), next(nullptr) {}
};

class MinPriorityQueue {
    Node* head;

public:
    MinPriorityQueue() : head(nullptr) {}

    ~MinPriorityQueue() {
        while (head) {
            Node* t = head;
            head = head->next;
            delete t;
        }
    }

    bool isEmpty() const { return head == nullptr; }

    // Keep nodes in ascending order: smallest value has highest priority.
    void enqueue(int x) {
        Node* n = new Node(x);
        if (!head || x < head->data) {
            n->next = head;
            head = n;
            cout << x << " inserted.\n";
            return;
        }

        Node* cur = head;
        while (cur->next && cur->next->data <= x)
            cur = cur->next;
        n->next = cur->next;
        cur->next = n;
        cout << x << " inserted.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Priority queue is empty.\n";
            return;
        }
        Node* t = head;
        cout << "Dequeued (highest priority): " << t->data << '\n';
        head = head->next;
        delete t;
    }

    void findMinimum() const {
        if (isEmpty()) cout << "Priority queue is empty.\n";
        else cout << "Minimum (highest priority): " << head->data << '\n';
    }

    void findMaximum() const {
        if (isEmpty()) {
            cout << "Priority queue is empty.\n";
            return;
        }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cout << "Maximum (lowest priority): " << cur->data << '\n';
    }

    void display() const {
        if (isEmpty()) {
            cout << "Priority queue is empty.\n";
            return;
        }
        cout << "Priority queue (highest to lowest priority): ";
        for (Node* cur = head; cur; cur = cur->next)
            cout << cur->data << ' ';
        cout << '\n';
    }
};

int main() {
    MinPriorityQueue pq;
    int ch, x;
    do {
        cout << "\n1.Enqueue  2.Dequeue  3.Find Maximum  4.Find Minimum  5.Display  0.Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> ch)) break;

        switch (ch) {
            case 1:
                cout << "Enter integer: ";
                if (cin >> x) pq.enqueue(x);
                else return 0;
                break;
            case 2: pq.dequeue(); break;
            case 3: pq.findMaximum(); break;
            case 4: pq.findMinimum(); break;
            case 5: pq.display(); break;
            case 0: cout << "Exiting.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
