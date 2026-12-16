#include <bits/stdc++.h>
using namespace std;

// B-Tree with minimum degree T = 3.
// Every non-root node contains 2 to 5 keys.
const int T = 3;

struct Node {
    int n;
    bool leaf;
    int key[2 * T - 1];
    Node* child[2 * T];

    explicit Node(bool isLeaf = true) : n(0), leaf(isLeaf) {
        for (int i = 0; i < 2 * T; i++) child[i] = nullptr;
    }
};

class BTree {
private:
    Node* root;

    Node* searchNode(Node* x, int k) const {
        int i = 0;
        while (i < x->n && k > x->key[i]) i++;
        if (i < x->n && x->key[i] == k) return x;
        if (x->leaf) return nullptr;
        return searchNode(x->child[i], k);
    }

    void splitChild(Node* parent, int i) {
        Node* y = parent->child[i];
        Node* z = new Node(y->leaf);
        z->n = T - 1;

        for (int j = 0; j < T - 1; j++)
            z->key[j] = y->key[j + T];

        if (!y->leaf)
            for (int j = 0; j < T; j++)
                z->child[j] = y->child[j + T];

        y->n = T - 1;

        for (int j = parent->n; j >= i + 1; j--)
            parent->child[j + 1] = parent->child[j];
        parent->child[i + 1] = z;

        for (int j = parent->n - 1; j >= i; j--)
            parent->key[j + 1] = parent->key[j];
        parent->key[i] = y->key[T - 1];
        parent->n++;
    }

    void insertNonFull(Node* x, int k) {
        int i = x->n - 1;
        if (x->leaf) {
            while (i >= 0 && x->key[i] > k) {
                x->key[i + 1] = x->key[i];
                i--;
            }
            x->key[i + 1] = k;
            x->n++;
        } else {
            while (i >= 0 && x->key[i] > k) i--;
            i++;
            if (x->child[i]->n == 2 * T - 1) {
                splitChild(x, i);
                if (k > x->key[i]) i++;
            }
            insertNonFull(x->child[i], k);
        }
    }

    int getPredecessor(Node* x) const {
        while (!x->leaf) x = x->child[x->n];
        return x->key[x->n - 1];
    }

    int getSuccessor(Node* x) const {
        while (!x->leaf) x = x->child[0];
        return x->key[0];
    }

    void borrowFromPrevious(Node* x, int idx) {
        Node* child = x->child[idx];
        Node* sibling = x->child[idx - 1];

        for (int i = child->n - 1; i >= 0; i--)
            child->key[i + 1] = child->key[i];
        if (!child->leaf)
            for (int i = child->n; i >= 0; i--)
                child->child[i + 1] = child->child[i];

        child->key[0] = x->key[idx - 1];
        if (!child->leaf)
            child->child[0] = sibling->child[sibling->n];

        x->key[idx - 1] = sibling->key[sibling->n - 1];
        child->n++;
        sibling->n--;
    }

    void borrowFromNext(Node* x, int idx) {
        Node* child = x->child[idx];
        Node* sibling = x->child[idx + 1];

        child->key[child->n] = x->key[idx];
        if (!child->leaf)
            child->child[child->n + 1] = sibling->child[0];

        x->key[idx] = sibling->key[0];
        for (int i = 1; i < sibling->n; i++)
            sibling->key[i - 1] = sibling->key[i];
        if (!sibling->leaf)
            for (int i = 1; i <= sibling->n; i++)
                sibling->child[i - 1] = sibling->child[i];

        child->n++;
        sibling->n--;
    }

    void mergeChildren(Node* x, int idx) {
        Node* child = x->child[idx];
        Node* sibling = x->child[idx + 1];

        child->key[T - 1] = x->key[idx];
        for (int i = 0; i < sibling->n; i++)
            child->key[i + T] = sibling->key[i];

        if (!child->leaf)
            for (int i = 0; i <= sibling->n; i++)
                child->child[i + T] = sibling->child[i];

        for (int i = idx + 1; i < x->n; i++)
            x->key[i - 1] = x->key[i];
        for (int i = idx + 2; i <= x->n; i++)
            x->child[i - 1] = x->child[i];

        child->n += sibling->n + 1;
        x->n--;
        delete sibling;
    }

    void fillChild(Node* x, int idx) {
        if (idx > 0 && x->child[idx - 1]->n >= T)
            borrowFromPrevious(x, idx);
        else if (idx < x->n && x->child[idx + 1]->n >= T)
            borrowFromNext(x, idx);
        else if (idx < x->n)
            mergeChildren(x, idx);
        else
            mergeChildren(x, idx - 1);
    }

    void removeFromNode(Node* x, int k) {
        int idx = 0;
        while (idx < x->n && x->key[idx] < k) idx++;

        if (idx < x->n && x->key[idx] == k) {
            if (x->leaf) {
                for (int i = idx + 1; i < x->n; i++)
                    x->key[i - 1] = x->key[i];
                x->n--;
            } else if (x->child[idx]->n >= T) {
                int pred = getPredecessor(x->child[idx]);
                x->key[idx] = pred;
                removeFromNode(x->child[idx], pred);
            } else if (x->child[idx + 1]->n >= T) {
                int succ = getSuccessor(x->child[idx + 1]);
                x->key[idx] = succ;
                removeFromNode(x->child[idx + 1], succ);
            } else {
                mergeChildren(x, idx);
                removeFromNode(x->child[idx], k);
            }
        } else {
            if (x->leaf) return;

            bool wasLastChild = (idx == x->n);
            if (x->child[idx]->n < T)
                fillChild(x, idx);

            if (wasLastChild && idx > x->n)
                removeFromNode(x->child[idx - 1], k);
            else
                removeFromNode(x->child[idx], k);
        }
    }

    void inorder(Node* x) const {
        int i;
        for (i = 0; i < x->n; i++) {
            if (!x->leaf) inorder(x->child[i]);
            cout << x->key[i] << ' ';
        }
        if (!x->leaf) inorder(x->child[i]);
    }

    void destroy(Node* x) {
        if (!x) return;
        if (!x->leaf)
            for (int i = 0; i <= x->n; i++) destroy(x->child[i]);
        delete x;
    }

public:
    BTree() : root(new Node()) {}
    ~BTree() { destroy(root); }

    bool search(int k) const { return searchNode(root, k) != nullptr; }

    void insert(int k) {
        if (search(k)) {
            cout << "Key already exists. Duplicate ignored.\n";
            return;
        }
        if (root->n == 2 * T - 1) {
            Node* newRoot = new Node(false);
            newRoot->child[0] = root;
            splitChild(newRoot, 0);
            root = newRoot;
        }
        insertNonFull(root, k);
    }

    void remove(int k) {
        if (!search(k)) {
            cout << "Key not found.\n";
            return;
        }
        removeFromNode(root, k);
        if (root->n == 0) {
            Node* oldRoot = root;
            if (root->leaf) root = new Node();
            else root = root->child[0];
            delete oldRoot;
        }
    }

    void displayLevelOrder() const {
        if (root->n == 0) {
            cout << "Tree is empty.\n";
            return;
        }
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            int count = (int)q.size();
            while (count--) {
                Node* cur = q.front();
                q.pop();
                cout << '[';
                for (int i = 0; i < cur->n; i++) {
                    if (i) cout << ' ';
                    cout << cur->key[i];
                }
                cout << "] ";
                if (!cur->leaf)
                    for (int i = 0; i <= cur->n; i++)
                        q.push(cur->child[i]);
            }
            cout << '\n';
        }
    }

    void displayInorder() const {
        if (root->n == 0) {
            cout << "Tree is empty.\n";
            return;
        }
        inorder(root);
        cout << '\n';
    }
};

int main() {
    BTree tree;
    int choice, key;

    do {
        cout << "\n===== B-TREE (MINIMUM DEGREE 3) =====\n";
        cout << "1. Insert key\n2. Delete key\n3. Search key\n";
        cout << "4. Display level-wise\n5. Inorder traversal\n0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Enter key to insert: ";
                cin >> key;
                tree.insert(key);
                cout << "B-Tree after insertion:\n";
                tree.displayLevelOrder();
                break;
            case 2:
                cout << "Enter key to delete: ";
                cin >> key;
                tree.remove(key);
                cout << "B-Tree after deletion:\n";
                tree.displayLevelOrder();
                break;
            case 3:
                cout << "Enter key to search: ";
                cin >> key;
                cout << (tree.search(key) ? "Key found.\n" : "Key not found.\n");
                break;
            case 4:
                cout << "Level-wise B-Tree:\n";
                tree.displayLevelOrder();
                break;
            case 5:
                cout << "Inorder traversal: ";
                tree.displayInorder();
                break;
            case 0:
                cout << "Exiting.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
