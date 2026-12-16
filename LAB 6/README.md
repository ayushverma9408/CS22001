# Lab 6 — Binary Search Tree and Runway Reservation

**Department:** Computer Science and Engineering, NIT Silchar  
**Course:** Data Structures and Algorithms Laboratory (CS22001)  
**Programme:** B.Tech. CSE, 3rd Semester, Section A  
**Date:** 11/09/2026  
**Language:** C++17

## Questions
1. Build a BST from at least 18 distinct keys, display in-order, pre-order and post-order traversals, and calculate height in edges.
2. Implement a runway reservation system that maintains landing times at least k minutes apart, with approximately O(log n) addition and deletion.

## Files
| File | Description |
|---|---|
| `Q1_BST_Construction_Traversal_Height.cpp` | BST insertion, three traversals and height |
| `Q1_Explanation.md` | Algorithms, height definition and complexity |
| `Q2_Runway_Reservation_System.cpp` | Ordered-set based runway reservation system |
| `Q2_Explanation.md` | Neighbour checks, data structure and complexity |

## Compile
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_BST_Construction_Traversal_Height.cpp -o q1
g++ -std=c++17 -Wall -Wextra -pedantic Q2_Runway_Reservation_System.cpp -o q2
```

For Q2, the minimum separation k is entered at runtime (use 3 minutes for the typical case). A separation exactly equal to k is accepted.
