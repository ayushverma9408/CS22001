#include <bits/stdc++.h>
using namespace std;

bool isOp(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}
int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    return 1;
}
bool rightAssoc(char c) { return c == '^'; }

int main() {
    string s;
    cout << "Enter infix expression: ";
    getline(cin, s);

    stack<char> st;
    vector<string> out;

    for (int i = 0; i < (int)s.size();) {
        unsigned char ch = (unsigned char)s[i];
        if (isspace(ch)) { ++i; continue; }

        if (isalnum(ch) || s[i] == '_') {
            string token;
            while (i < (int)s.size() &&
                   (isalnum((unsigned char)s[i]) || s[i] == '_'))
                token += s[i++];
            out.push_back(token);
        } else if (s[i] == '(') {
            st.push(s[i++]);
        } else if (s[i] == ')') {
            while (!st.empty() && st.top() != '(') {
                out.push_back(string(1, st.top())); st.pop();
            }
            if (st.empty()) {
                cout << "Mismatched parentheses.\n"; return 0;
            }
            st.pop(); ++i;
        } else if (isOp(s[i]) || s.compare(i, 3, "\xE2\x86\x91") == 0) {
            bool arrow = s.compare(i, 3, "\xE2\x86\x91") == 0;
            char op = arrow ? '^' : s[i];
            while (!st.empty() && st.top() != '(' &&
                   (prec(st.top()) > prec(op) ||
                    (prec(st.top()) == prec(op) && !rightAssoc(op)))) {
                out.push_back(string(1, st.top())); st.pop();
            }
            st.push(op); i += arrow ? 3 : 1;
        } else {
            cout << "Invalid character in expression.\n"; return 0;
        }
    }

    while (!st.empty()) {
        if (st.top() == '(') {
            cout << "Mismatched parentheses.\n"; return 0;
        }
        out.push_back(string(1, st.top())); st.pop();
    }

    cout << "Postfix: ";
    for (int i = 0; i < (int)out.size(); ++i)
        cout << (i ? " " : "") << out[i];
    cout << '\n';
    return 0;
}
