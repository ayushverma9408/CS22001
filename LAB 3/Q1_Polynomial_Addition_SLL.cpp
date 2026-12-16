#include <bits/stdc++.h>
using namespace std;

struct Node {
    int coeff, exp;
    Node *next;
    Node(int c, int e) : coeff(c), exp(e), next(nullptr) {}
};

// Keep terms in descending exponent order and combine equal powers.
void insertTerm(Node *&head, int c, int e) {
    if (c == 0) return;
    Node *prev = nullptr, *cur = head;
    while (cur && cur->exp > e) {
        prev = cur;
        cur = cur->next;
    }
    if (cur && cur->exp == e) {
        cur->coeff += c;
        if (cur->coeff == 0) {
            if (prev) prev->next = cur->next;
            else head = cur->next;
            delete cur;
        }
        return;
    }
    Node *nw = new Node(c, e);
    nw->next = cur;
    if (prev) prev->next = nw;
    else head = nw;
}

Node *readPolynomial() {
    Node *head = nullptr;
    int n;
    cout << "Enter number of non-zero terms: ";
    cin >> n;
    cout << "Enter each term as coefficient exponent (e.g. 5 4 means 5x^4):\n";
    for (int i = 0; i < n; i++) {
        int c, e;
        cin >> c >> e;
        insertTerm(head, c, e);
    }
    return head;
}

void display(Node *head) {
    if (!head) { cout << "0"; return; }
    bool first = true;
    for (Node *p = head; p; p = p->next) {
        int c = p->coeff;
        if (!first) cout << (c > 0 ? " + " : " - ");
        else if (c < 0) cout << "-";
        int a = abs(c);
        if (p->exp == 0 || a != 1) cout << a;
        if (p->exp > 0) {
            cout << "x";
            if (p->exp > 1) cout << "^" << p->exp;
        }
        first = false;
    }
}

void freeList(Node *&head) {
    while (head) {
        Node *tmp = head;
        head = head->next;
        delete tmp;
    }
}

int main() {
    cout << "Polynomial P1\n";
    Node *p1 = readPolynomial();
    cout << "Polynomial P2\n";
    Node *p2 = readPolynomial();

    Node *sum = nullptr;
    for (Node *p = p1; p; p = p->next) insertTerm(sum, p->coeff, p->exp);
    for (Node *p = p2; p; p = p->next) insertTerm(sum, p->coeff, p->exp);

    cout << "\nP1 = "; display(p1);
    cout << "\nP2 = "; display(p2);
    cout << "\nPres = "; display(sum);
    cout << "\n";

    freeList(p1);
    freeList(p2);
    freeList(sum);
    return 0;
}
