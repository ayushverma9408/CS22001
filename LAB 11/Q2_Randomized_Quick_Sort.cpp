#include <bits/stdc++.h>
using namespace std;

int partitionArray(vector<int>& a, int l, int r, int pivotIndex) {
    int pivot = a[pivotIndex];
    swap(a[pivotIndex], a[r]);
    int store = l;

    for (int i = l; i < r; ++i) {
        if (a[i] <= pivot) {
            swap(a[i], a[store]);
            ++store;
        }
    }
    swap(a[store], a[r]);
    return store;
}

void printArray(const vector<int>& a, const string& label) {
    cout << label << "\n";
    for (int x : a) cout << x << " ";
    cout << "\n\n";
}

int randomizedQuickSort(vector<int>& a, int l, int r, mt19937& rng, int& pass) {
    if (l >= r) return 0;

    int pivotIndex;
    // Prescribed random choices from the assignment:
    // initial full range: index 4 (55), left range: index 1 (22),
    // right range: index 6 (77). Other ranges use the RNG.
    if (l == 0 && r == 7) pivotIndex = 4;
    else if (l == 0 && r == 3) pivotIndex = 1;
    else if (l == 5 && r == 7) pivotIndex = 6;
    else {
        uniform_int_distribution<int> dist(l, r);
        pivotIndex = dist(rng);
    }

    int pivotValue = a[pivotIndex];
    int p = partitionArray(a, l, r, pivotIndex);
    ++pass;
    cout << "Partition " << pass << ": range [" << l << ", " << r << "]"
         << ", pivot value " << pivotValue << " (chosen index " << pivotIndex
         << "), final index " << p << "\n";
    printArray(a, "Array after partition:");

    randomizedQuickSort(a, l, p - 1, rng, pass);
    randomizedQuickSort(a, p + 1, r, rng, pass);
    return 0;
}

int main() {
    vector<int> a = {11, 22, 33, 44, 55, 66, 77, 88};
    mt19937 rng(2026);
    int pass = 0;

    cout << "Q2: RANDOMIZED QUICK SORT (Lomuto partition)\n";
    printArray(a, "Initial array:");
    randomizedQuickSort(a, 0, (int)a.size() - 1, rng, pass);
    printArray(a, "Final sorted array:");
    return 0;
}