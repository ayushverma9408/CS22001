# Lab 8 — Array Group Reversal and Eigenvalues

**Course:** Data Structures and Algorithms Laboratory (CS22001)  
**Programme:** B.Tech. CSE, 3rd Semester, Section A  
**Date:** 09/10/2026  
**Language:** C++17

## Questions
1. Reverse the elements of an array in consecutive groups of size k, including the final shorter group.
2. Read a 6 × 6 real matrix and approximate its eigenvalues using the shifted QR algorithm; display the real eigenvalues detected within a numerical tolerance.

## Files
| File | Description |
|---|---|
| `Q1_Reverse_Array_In_Groups.cpp` | Runtime input and in-place reversal of each group |
| `Q1_Explanation.md` | Algorithm, example, edge cases and complexity |
| `Q2_Real_Eigenvalues_QR_Algorithm.cpp` | Householder QR factorization and shifted QR eigenvalue iteration |
| `Q2_Explanation.md` | QR method, numerical tolerance and viva points |

## Compile
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_Reverse_Array_In_Groups.cpp -o q1
g++ -std=c++17 -Wall -Wextra -pedantic Q2_Real_Eigenvalues_QR_Algorithm.cpp -o q2
```

**Numerical note:** Q2 prints approximate eigenvalues. The imaginary-part tolerance is used to classify computed eigenvalues as real; numerical convergence depends on the input matrix and its conditioning.
