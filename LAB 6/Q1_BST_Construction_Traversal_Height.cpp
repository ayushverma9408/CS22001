#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    Node *left, *right;
    Node(int x) : key(x), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int x) {
    if (!root) return new Node(x);
    if (x < root->key) root->left = insertNode(root->left, x);
    else if (x > root->key) root->right = insertNode(root->right, x);
    return root; // Duplicate keys are ignored.
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << ' ';
    inorder(root->right);
}

void preorder(Node* root) {
    if (!root) return;
    cout << root->key << ' ';
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->key << ' ';
}

// Height is measured in edges: empty tree = -1, leaf = 0.
int height(Node* root) {
    if (!root) return -1;
    return 1 + max(height(root->left), height(root->right));
}

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int n;
    cout << "Enter number of keys (at least 18): ";
    if (!(cin >> n) || n < 18) {
        cout << "Please enter at least 18 keys.\n";
        return 0;
    }

    set<int> seen;
    cout << "Enter " << n << " distinct keys:\n";
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(cin >> x)) {
            cout << "Invalid input.\n";
            freeTree(root);
            return 0;
        }
        if (!seen.insert(x).second) {
            cout << "Duplicate key " << x << " ignored; enter a replacement key.\n";
            --i;
            continue;
        }
        root = insertNode(root, x);
    }

    cout << "\nIn-order: ";
    inorder(root);
    cout << "\nPre-order: ";
    preorder(root);
    cout << "\nPost-order: ";
    postorder(root);
    cout << "\nHeight of BST (in edges): " << height(root) << '\n';

    freeTree(root);
    return 0;
}
