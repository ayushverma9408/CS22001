#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cout << "Enter array size n: ";
    cin >> n;
    if (n <= 0) { cout << "Array size must be positive.\n"; return 0; }
    vector<int> a(n);
    cout << "Enter " << n << " array elements: ";
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << "Enter group size k: ";
    cin >> k;
    if (k <= 0) { cout << "Group size must be positive.\n"; return 0; }

    for (int i = 0; i < n; i += k) {
        int l = i, r = min(i + k - 1, n - 1);
        while (l < r) swap(a[l++], a[r--]);
    }
    cout << "Array after reversing groups: ";
    for (int x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
