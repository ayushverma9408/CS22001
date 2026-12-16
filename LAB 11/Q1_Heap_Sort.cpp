#include <bits/stdc++.h>
using namespace std;

void printArray(const vector<int>& a, int heapSize, const string& label) {
    cout << label << "\n";
    cout << "Array: ";
    for (int x : a) cout << x << " ";
    cout << "\nHeap portion: ";
    for (int i = 0; i < heapSize; ++i) cout << a[i] << " ";
    cout << "| Sorted portion: ";
    for (int i = heapSize; i < (int)a.size(); ++i) cout << a[i] << " ";
    cout << "\n\n";
}

void maxHeapify(vector<int>& a, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;

    if (largest != i) {
        swap(a[i], a[largest]);
        maxHeapify(a, n, largest);
    }
}

int main() {
    vector<int> a = {42, 19, 67, 8, 53, 31, 90, 14, 26};
    int n = (int)a.size();

    cout << "Q1: BUILD-MAX-HEAP\nInitial array: ";
    for (int x : a) cout << x << " ";
    cout << "\n\n";

    for (int i = n / 2 - 1; i >= 0; --i) {
        maxHeapify(a, n, i);
        printArray(a, n, "After Max-Heapify at index " + to_string(i) + ":");
    }

    cout << "Max-Heap as a complete binary tree (level order):\n";
    for (int i = 0; i < n; ++i) {
        cout << a[i] << " ";
        if (i == 0 || i == 2 || i == 6) cout << "\n";
    }
    cout << "\n";

    cout << "Q1: HEAP SORT EXTRACTION PHASE\n";
    for (int end = n - 1; end > 0; --end) {
        swap(a[0], a[end]);
        printArray(a, end, "After swapping root with index " + to_string(end) + ":");
        maxHeapify(a, end, 0);
        printArray(a, end, "After Max-Heapify on heap size " + to_string(end) + ":");
    }

    cout << "Final sorted array: ";
    for (int x : a) cout << x << " ";
    cout << "\n";
    return 0;
}