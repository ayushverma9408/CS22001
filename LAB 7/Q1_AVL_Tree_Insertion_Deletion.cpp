#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key, ht;
    Node *left, *right;
    Node(int x) : key(x), ht(1), left(nullptr), right(nullptr) {}
};

int height(Node* p) { return p ? p->ht : 0; }

void update(Node* p) {
    if (p) p->ht = 1 + max(height(p->left), height(p->right));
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

Node* insertNode(Node* root, int key) {
    if (!root) return new Node(key);

    if (key < root->key) root->left = insertNode(root->left, key);
    else if (key > root->key) root->right = insertNode(root->right, key);
    else return root;

    update(root);
    int bf = balance(root);

    if (bf > 1 && key < root->left->key) return rotateRight(root); // LL
    if (bf < -1 && key > root->right->key) return rotateLeft(root); // RR
    if (bf > 1 && key > root->left->key) { // LR
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (bf < -1 && key < root->right->key) { // RL
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}

Node* minNode(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (!root) return nullptr;

    if (key < root->key) root->left = deleteNode(root->left, key);
    else if (key > root->key) root->right = deleteNode(root->right, key);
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

    update(root);
    int bf = balance(root);

    if (bf > 1 && balance(root->left) >= 0) return rotateRight(root); // LL
    if (bf > 1 && balance(root->left) < 0) { // LR
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (bf < -1 && balance(root->right) <= 0) return rotateLeft(root); // RR
    if (bf < -1 && balance(root->right) > 0) { // RL
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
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

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    vector<int> keys = {52, 27, 9, 47, 65, 68, 66, 36, 48, 5, 39, 15, 29, 51, 75};
    Node* root = nullptr;

    for (int x : keys) root = insertNode(root, x);

    cout << "Pre-order before deletion: ";
    preorder(root);
    cout << "\nPost-order before deletion: ";
    postorder(root);

    root = deleteNode(root, 48);
    cout << "\n\nPre-order after deleting 48: ";
    preorder(root);
    cout << '\n';

    freeTree(root);
    return 0;
}
