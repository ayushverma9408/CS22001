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

vector<string> toPostfix(const string& s) {
    vector<string> out;
    stack<char> st;
    for (int i = 0; i < (int)s.size();) {
        if (isspace((unsigned char)s[i])) { ++i; continue; }
        if (isdigit((unsigned char)s[i]) || s[i] == '.') {
            string num;
            while (i < (int)s.size() &&
                   (isdigit((unsigned char)s[i]) || s[i] == '.'))
                num += s[i++];
            out.push_back(num);
        } else if (s[i] == '(') {
            st.push(s[i++]);
        } else if (s[i] == ')') {
            while (!st.empty() && st.top() != '(') {
                out.push_back(string(1, st.top())); st.pop();
            }
            if (st.empty()) return {}; // unmatched closing parenthesis
            st.pop();
            ++i;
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
            cerr << "Invalid character in expression.\n";
            return {};
        }
    }
    while (!st.empty()) {
        if (st.top() == '(') return {}; // unmatched opening parenthesis
        out.push_back(string(1, st.top()));
        st.pop();
    }
    return out;
}

bool evaluate(const vector<string>& p, double& ans) {
    stack<double> st;
    for (const string& t : p) {
        if (!t.empty() && (isdigit((unsigned char)t[0]) || t[0] == '.')) {
            try {
                size_t used = 0;
                double value = stod(t, &used);
                if (used != t.size()) return false; // reject malformed numbers such as 1.2.3
                st.push(value);
            } catch (...) {
                return false;
            }
        } else {
            if (st.size() < 2) return false;
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            if (t == "+") st.push(a + b);
            else if (t == "-") st.push(a - b);
            else if (t == "*") st.push(a * b);
            else if (t == "/") {
                if (b == 0) return false;
                st.push(a / b);
            } else if (t == "^") st.push(pow(a, b));
            else return false;
        }
    }
    if (st.size() != 1) return false;
    ans = st.top();
    return true;
}

int main() {
    string s;
    cout << "Enter infix expression: ";
    getline(cin, s);
    vector<string> p = toPostfix(s);
    if (p.empty()) { cout << "Invalid expression.\n"; return 0; }

    cout << "Postfix: ";
    for (int i = 0; i < (int)p.size(); ++i)
        cout << (i ? " " : "") << p[i];
    cout << '\n';

    double ans;
    if (!evaluate(p, ans)) cout << "Cannot evaluate this expression.\n";
    else cout << "Result: " << setprecision(12) << ans << '\n';
    return 0;
}
