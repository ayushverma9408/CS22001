#include <bits/stdc++.h>
using namespace std;

long long comparisons = 0;

void printArray(const vector<int>& a, const string& label) {
    cout << label << "\n";
    for (int x : a) cout << x << " ";
    cout << "\n\n";
}

void mergeParts(vector<int>& a, int l, int m, int r) {
    vector<int> left(a.begin() + l, a.begin() + m + 1);
    vector<int> right(a.begin() + m + 1, a.begin() + r + 1);
    int i = 0, j = 0, k = l;

    while (i < (int)left.size() && j < (int)right.size()) {
        ++comparisons; // Count only comparisons between array values.
        if (left[i] <= right[j]) a[k++] = left[i++];
        else a[k++] = right[j++];
    }
    while (i < (int)left.size()) a[k++] = left[i++];
    while (j < (int)right.size()) a[k++] = right[j++];

    cout << "Merged range [" << l << ", " << r << "]: ";
    for (int x : a) cout << x << " ";
    cout << "\n";
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    mergeParts(a, l, m, r);
}

int main() {
    vector<int> a = {38, 27, 43, 3, 9, 82, 27, 10};
    cout << "Q3: MERGE SORT\n";
    printArray(a, "Initial array:");
    mergeSort(a, 0, (int)a.size() - 1);
    printArray(a, "Final sorted array:");
    cout << "Total element-to-element comparisons = " << comparisons << "\n";
    return 0;
}