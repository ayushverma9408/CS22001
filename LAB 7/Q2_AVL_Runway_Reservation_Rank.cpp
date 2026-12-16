#include <bits/stdc++.h>
using namespace std;

// AVL order-statistic tree: each node stores subtree size for Rank(t).
struct Node {
    double key;
    int ht, sz;
    Node *left, *right;
    explicit Node(double x) : key(x), ht(1), sz(1), left(nullptr), right(nullptr) {}
};

int height(Node* p) { return p ? p->ht : 0; }
int sizeOf(Node* p) { return p ? p->sz : 0; }

void update(Node* p) {
    if (!p) return;
    p->ht = 1 + max(height(p->left), height(p->right));
    p->sz = 1 + sizeOf(p->left) + sizeOf(p->right);
}

int balance(Node* p) {
    return p ? height(p->left) - height(p->right) : 0;
}

Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* t = x->right;
    x->right = y;
    y->left = t;
    update(y);
    update(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* t = y->left;
    y->left = x;
    x->right = t;
    update(x);
    update(y);
    return y;
}

Node* rebalance(Node* p) {
    if (!p) return p;
    update(p);
    int bf = balance(p);

    if (bf > 1) {
        if (balance(p->left) < 0) p->left = rotateLeft(p->left);
        return rotateRight(p);
    }
    if (bf < -1) {
        if (balance(p->right) > 0) p->right = rotateRight(p->right);
        return rotateLeft(p);
    }
    return p;
}

Node* insertNode(Node* root, double t) {
    if (!root) return new Node(t);
    if (t < root->key) root->left = insertNode(root->left, t);
    else if (t > root->key) root->right = insertNode(root->right, t);
    else return root; // One reservation per exact landing time.
    return rebalance(root);
}

Node* minNode(Node* p) {
    while (p && p->left) p = p->left;
    return p;
}

Node* deleteNode(Node* root, double t) {
    if (!root) return nullptr;
    if (t < root->key) root->left = deleteNode(root->left, t);
    else if (t > root->key) root->right = deleteNode(root->right, t);
    else {
        if (!root->left || !root->right) {
            Node* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        Node* succ = minNode(root->right);
        root->key = succ->key;
        root->right = deleteNode(root->right, succ->key);
    }
    return rebalance(root);
}

// Number of reservations with landing time <= t.
int rankTime(Node* root, double t) {
    int ans = 0;
    while (root) {
        if (t < root->key) {
            root = root->left;
        } else {
            ans += sizeOf(root->left) + 1;
            root = root->right;
        }
    }
    return ans;
}

bool contains(Node* root, double t) {\n    while (root) {\n        if (t < root->key) root = root->left;\n        else if (t > root->key) root = root->right;\n        else return true;\n    }\n    return false;\n}\n\nvoid inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << ' ';
    inorder(root->right);
}

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

class Runway {
    Node* root = nullptr;
    double k;

public:
    explicit Runway(double gap) : k(gap) {}
    ~Runway() { freeTree(root); }

    void reserve(double t) {
        Node* cur = root;
        Node* pred = nullptr;
        Node* succ = nullptr;

        while (cur) {
            if (t < cur->key) {
                succ = cur;
                cur = cur->left;
            } else if (t > cur->key) {
                pred = cur;
                cur = cur->right;
            } else {
                cout << "That exact time is already reserved.\n";
                return;
            }
        }

        if (succ && succ->key - t < k) {
            cout << "Rejected: too close to next reservation (" << succ->key << ").\n";
            return;
        }
        if (pred && t - pred->key < k) {
            cout << "Rejected: too close to previous reservation (" << pred->key << ").\n";
            return;
        }

        root = insertNode(root, t);
        cout << "Reservation accepted.\n";
    }

    void landed(double t) {
        if (!contains(root, t)) {
            cout << "No reservation found at that exact time.\n";
            return;
        }
        root = deleteNode(root, t);
        cout << "Reservation removed.\n";
    }

    void rankQuery(double t) const {
        cout << "Rank(" << t << ") = " << rankTime(root, t)
             << " (reservations at or before this time).\n";
    }

    void display() const {
        if (!root) {
            cout << "No reservations.\n";
            return;
        }
        cout << "Reserved times in order: ";
        inorder(root);
        cout << '\n';
    }
};

int main() {
    double k;
    cout << "Enter minimum separation k in minutes (e.g. 3): ";
    if (!(cin >> k) || k <= 0) {
        cout << "Invalid separation.\n";
        return 0;
    }

    Runway r(k);
    int ch;
    double t;
    do {
        cout << "\n1.Reserve  2.Remove after landing  3.Rank(t)  4.Display  0.Exit\n";
        cout << "Choice: ";
        if (!(cin >> ch)) break;
        switch (ch) {
            case 1:
                cout << "Landing time: ";
                if (!(cin >> t)) return 0;
                r.reserve(t);
                break;
            case 2:
                cout << "Landed time to remove: ";
                if (!(cin >> t)) return 0;
                r.landed(t);
                break;
            case 3:
                cout << "Query time t: ";
                if (!(cin >> t)) return 0;
                r.rankQuery(t);
                break;
            case 4: r.display(); break;
            case 0: cout << "Exiting.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
