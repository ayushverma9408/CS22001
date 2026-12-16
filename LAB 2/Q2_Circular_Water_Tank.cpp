#include <bits/stdc++.h>
using namespace std;

struct Node {
    int tankID;
    double waterLevel;
    Node *next;
    Node(int id, double level) : tankID(id), waterLevel(level), next(nullptr) {}
};

void addTank(Node *&tail, int id, double level) {
    Node *nw = new Node(id, level);
    if (!tail) {
        tail = nw;
        tail->next = tail;
    } else {
        nw->next = tail->next;
        tail->next = nw;
        tail = nw;
    }
}

void display(Node *tail) {
    if (!tail) { cout << "No tanks in the system.\n"; return; }
    Node *p = tail->next;
    cout << "TankID\tWater level (litres)\n";
    do {
        cout << p->tankID << "\t" << p->waterLevel << "\n";
        p = p->next;
    } while (p != tail->next);
}

bool updateLevel(Node *tail, int id, double level) {
    if (!tail) return false;
    Node *p = tail->next;
    do {
        if (p->tankID == id) {
            p->waterLevel = level;
            return true;
        }
        p = p->next;
    } while (p != tail->next);
    return false;
}

// Exactly one complete circular traversal: O(n) time, O(1) extra space.
void lowestLevel(Node *tail) {
    if (!tail) { cout << "No tanks available.\n"; return; }
    Node *p = tail->next;
    Node *mn = p;
    do {
        if (p->waterLevel < mn->waterLevel) mn = p;
        p = p->next;
    } while (p != tail->next);
    cout << "Tank with lowest water level:\n"
         << "Tank ID: " << mn->tankID
         << "\nWater level: " << mn->waterLevel << " litres\n";
}

void freeList(Node *&tail) {
    if (!tail) return;
    Node *head = tail->next;
    tail->next = nullptr;
    while (head) {
        Node *tmp = head;
        head = head->next;
        delete tmp;
    }
    tail = nullptr;
}

int main() {
    Node *tail = nullptr;
    int n;
    cout << "Enter number of water tanks: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        int id; double level;
        cout << "Enter tankID and waterLevel (litres): ";
        cin >> id >> level;
        addTank(tail, id, level);
    }

    int ch;
    do {
        cout << "\n--- Circular Water Tank System ---\n"
             << "1. Display all tanks\n"
             << "2. Update water level by tankID\n"
             << "3. Find tank with lowest water level\n"
             << "0. Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) display(tail);
        else if (ch == 2) {
            int id; double level;
            cout << "Enter tankID and new water level: ";
            cin >> id >> level;
            if (updateLevel(tail, id, level)) cout << "Water level updated.\n";
            else cout << "Tank ID not found.\n";
        } else if (ch == 3) lowestLevel(tail);
        else if (ch != 0) cout << "Invalid choice.\n";
    } while (ch != 0);

    freeList(tail);
    return 0;
}
