# Lab 11 — Sorting Algorithms (CS22001)

**Date:** 20/11/2026 | **B.Tech. CSE, 3rd Semester, Section A**

| Question | Topic | Source file |
|---|---|---|
| Q1 | Bottom-up Build-Max-Heap and Heap Sort extraction trace | `Q1_Heap_Sort.cpp` |
| Q2 | Randomized Quick Sort with the prescribed pivot choices | `Q2_Randomized_Quick_Sort.cpp` |
| Q3 | Merge Sort with every merge and comparison count | `Q3_Merge_Sort.cpp` |

## Compile and run
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_Heap_Sort.cpp -o heap
./heap

g++ -std=c++17 -Wall -Wextra -pedantic Q2_Randomized_Quick_Sort.cpp -o quick
./quick

g++ -std=c++17 -Wall -Wextra -pedantic Q3_Merge_Sort.cpp -o merge
./merge
```

## Expected final results
- Q1 sorted array: `8 14 19 26 31 42 53 67 90`
- Q2 sorted array: `11 22 33 44 55 66 77 88`
- Q3 sorted array: `3 9 10 27 27 38 43 82`; element-to-element comparisons: **17**.

See [Explanation.md](./Explanation.md) for the full construction/extraction trace, partition details, merge trace, complexity and viva questions.
