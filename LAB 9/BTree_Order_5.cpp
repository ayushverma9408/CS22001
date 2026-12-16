#include <bits/stdc++.h>
using namespace std;

// B-Tree of ORDER 5:
// Maximum children = 5, maximum keys = 4.
// Minimum children of a non-root internal node = ceil(5/2) = 3.
// Minimum keys in a non-root node = 2.

const int ORDER = 5;
const int MAX_KEYS = ORDER - 1;
const int MIN_KEYS = (ORDER + 1) / 2 - 1;

struct Node {
    vector<int> key;
    vector<Node*> child;

    bool leaf() const {
        return child.empty();
    }
};

class BTree {
private:
    Node* root;

    // Insert into a subtree. If it splits, return the promoted key
    // and the pointer to the new right node.
    pair<int, Node*> insertRec(Node* x, int k, bool& split) {
        if (x->leaf()) {
            x->key.insert(lower_bound(x->key.begin(), x->key.end(), k), k);
        } else {
            int i = upper_bound(x->key.begin(), x->key.end(), k) - x->key.begin();
            bool childSplit = false;
            auto res = insertRec(x->child[i], k, childSplit);

            if (childSplit) {
                x->key.insert(x->key.begin() + i, res.first);
                x->child.insert(x->child.begin() + i + 1, res.second);
            }
        }

        if ((int)x->key.size() <= MAX_KEYS) {
            split = false;
            return {0, nullptr};
        }

        // Five keys: promote the middle key (index 2).
        int mid = (int)x->key.size() / 2;
        int promoted = x->key[mid];

        Node* right = new Node();
        right->key.assign(x->key.begin() + mid + 1, x->key.end());
        x->key.erase(x->key.begin() + mid, x->key.end());

        if (!x->child.empty()) {
            right->child.assign(x->child.begin() + mid + 1, x->child.end());
            x->child.erase(x->child.begin() + mid + 1, x->child.end());
        }

        split = true;
        return {promoted, right};
    }

    void fixUnderflow(Node* parent, int i) {
        Node* cur = parent->child[i];

        // Borrow from left sibling.
        if (i > 0 && (int)parent->child[i - 1]->key.size() > MIN_KEYS) {
            Node* left = parent->child[i - 1];
            cur->key.insert(cur->key.begin(), parent->key[i - 1]);
            parent->key[i - 1] = left->key.back();
            left->key.pop_back();

            if (!left->child.empty()) {
                cur->child.insert(cur->child.begin(), left->child.back());
                left->child.pop_back();
            }
            return;
        }

        // Borrow from right sibling.
        if (i < (int)parent->key.size() &&
            (int)parent->child[i + 1]->key.size() > MIN_KEYS) {
            Node* right = parent->child[i + 1];
            cur->key.push_back(parent->key[i]);
            parent->key[i] = right->key.front();
            right->key.erase(right->key.begin());

            if (!right->child.empty()) {
                cur->child.push_back(right->child.front());
                right->child.erase(right->child.begin());
            }
            return;
        }

        // Neither sibling can lend: merge with an adjacent sibling.
        if (i > 0) {
            Node* left = parent->child[i - 1];
            left->key.push_back(parent->key[i - 1]);
            left->key.insert(left->key.end(), cur->key.begin(), cur->key.end());
            left->child.insert(left->child.end(), cur->child.begin(), cur->child.end());

            parent->key.erase(parent->key.begin() + i - 1);
            parent->child.erase(parent->child.begin() + i);
            delete cur;
        } else {
            Node* right = parent->child[i + 1];
            cur->key.push_back(parent->key[i]);
            cur->key.insert(cur->key.end(), right->key.begin(), right->key.end());
            cur->child.insert(cur->child.end(), right->child.begin(), right->child.end());

            parent->key.erase(parent->key.begin() + i);
            parent->child.erase(parent->child.begin() + i + 1);
            delete right;
        }
    }

    void eraseRec(Node* x, int k) {
        int i = lower_bound(x->key.begin(), x->key.end(), k) - x->key.begin();

        if (i < (int)x->key.size() && x->key[i] == k) {
            if (x->leaf()) {
                x->key.erase(x->key.begin() + i);
            } else {
                Node* p = x->child[i];
                while (!p->leaf()) p = p->child.back();
                int pred = p->key.back();
                x->key[i] = pred;
                eraseRec(x->child[i], pred);
                if ((int)x->child[i]->key.size() < MIN_KEYS)
                    fixUnderflow(x, i);
            }
            return;
        }

        if (x->leaf()) return;

        eraseRec(x->child[i], k);
        if ((int)x->child[i]->key.size() < MIN_KEYS)
            fixUnderflow(x, i);
    }

    bool findRec(Node* x, int k) const {
        int i = lower_bound(x->key.begin(), x->key.end(), k) - x->key.begin();
        if (i < (int)x->key.size() && x->key[i] == k) return true;
        if (x->leaf()) return false;
        return findRec(x->child[i], k);
    }

    void inorderRec(Node* x) const {
        for (int i = 0; i < (int)x->key.size(); i++) {
            if (!x->child.empty()) inorderRec(x->child[i]);
            cout << x->key[i] << ' ';
        }
        if (!x->child.empty()) inorderRec(x->child.back());
    }

    void levelRec(const Node* x) const {
        queue<const Node*> q;
        q.push(x);
        while (!q.empty()) {
            int sz = (int)q.size();
            while (sz--) {
                const Node* cur = q.front();
                q.pop();
                cout << '[';
                for (int i = 0; i < (int)cur->key.size(); i++) {
                    if (i) cout << " | ";
                    cout << cur->key[i];
                }
                cout << "] ";
                for (Node* c : cur->child) q.push(c);
            }
            cout << '\n';
        }
    }

    void destroy(Node* x) {
        if (!x) return;
        for (Node* c : x->child) destroy(c);
        delete x;
    }

public:
    BTree() : root(nullptr) {}
    ~BTree() { destroy(root); }

    bool search(int k) const {
        return root && findRec(root, k);
    }

    void insert(int k) {
        if (search(k)) {
            cout << "Duplicate key ignored.\n";
            return;
        }

        if (!root) {
            root = new Node();
            root->key.push_back(k);
            return;
        }

        bool split = false;
        auto res = insertRec(root, k, split);
        if (split) {
            Node* newRoot = new Node();
            newRoot->key.push_back(res.first);
            newRoot->child.push_back(root);
            newRoot->child.push_back(res.second);
            root = newRoot;
        }
    }

    void remove(int k) {
        if (!search(k)) {
            cout << "Key not found.\n";
            return;
        }

        eraseRec(root, k);

        if (root->key.empty()) {
            Node* oldRoot = root;
            root = root->child.empty() ? nullptr : root->child[0];
            oldRoot->child.clear();
            delete oldRoot;
        }
    }

    void display() const {
        if (!root) {
            cout << "Tree is empty.\n";
            return;
        }
        levelRec(root);
    }

    void inorder() const {
        if (!root) {
            cout << "Tree is empty.\n";
            return;
        }
        inorderRec(root);
        cout << '\n';
    }
};

int main() {
    BTree tree;
    int ch, x;

    do {
        cout << "\n===== B-TREE OF ORDER 5 =====\n";
        cout << "1. Insert\n2. Delete\n3. Search\n";
        cout << "4. Display level-wise\n5. Inorder traversal\n0. Exit\n";
        cout << "Choice: ";
        if (!(cin >> ch)) break;

        if (ch == 1) {
            cout << "Key: ";
            cin >> x;
            tree.insert(x);
            tree.display();
        } else if (ch == 2) {
            cout << "Key: ";
            cin >> x;
            tree.remove(x);
            tree.display();
        } else if (ch == 3) {
            cout << "Key: ";
            cin >> x;
            cout << (tree.search(x) ? "Key found.\n" : "Key not found.\n");
        } else if (ch == 4) {
            tree.display();
        } else if (ch == 5) {
            tree.inorder();
        } else if (ch != 0) {
            cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
