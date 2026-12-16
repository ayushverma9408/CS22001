#include <bits/stdc++.h>
using namespace std;

class CircularQueue {
    static const int SIZE = 5;
    int a[SIZE];
    int front, rear, cnt;

public:
    CircularQueue() : front(0), rear(-1), cnt(0) {}

    bool isEmpty() const { return cnt == 0; }
    bool isFull() const { return cnt == SIZE; }

    void enqueue(int x) {
        if (isFull()) {
            cout << "Queue is full. Cannot enqueue.\n";
            return;
        }
        rear = (rear + 1) % SIZE;
        a[rear] = x;
        ++cnt;
        cout << x << " inserted.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty. Cannot dequeue.\n";
            return;
        }
        cout << "Deleted: " << a[front] << '\n';
        front = (front + 1) % SIZE;
        --cnt;
        if (cnt == 0) {
            front = 0;
            rear = -1;
        }
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Queue (front to rear): ";
        for (int i = 0; i < cnt; ++i)
            cout << a[(front + i) % SIZE] << ' ';
        cout << '\n';
    }
};

int main() {
    CircularQueue q;
    int ch, x;
    do {
        cout << "\n1.Enqueue  2.Dequeue  3.Is Full  4.Is Empty  5.Display  0.Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> ch)) break;

        switch (ch) {
            case 1:
                cout << "Enter value: ";
                if (cin >> x) q.enqueue(x);
                else return 0;
                break;
            case 2: q.dequeue(); break;
            case 3: cout << (q.isFull() ? "Queue is full.\n" : "Queue is not full.\n"); break;
            case 4: cout << (q.isEmpty() ? "Queue is empty.\n" : "Queue is not empty.\n"); break;
            case 5: q.display(); break;
            case 0: cout << "Exiting.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
