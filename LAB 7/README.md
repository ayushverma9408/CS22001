# Lab 7 — AVL Tree and Runway Reservation with Rank

**Department:** Computer Science and Engineering, NIT Silchar  
**Course:** Data Structures and Algorithms Laboratory (CS22001)  
**Programme:** B.Tech. CSE, 3rd Semester, Section A  
**Date:** 18/09/2026  
**Language:** C++17

## Questions
1. Construct an AVL tree using the 15 specified keys, display pre-order and post-order traversals, delete key 48, and display the resulting pre-order traversal.
2. Implement runway reservations using an AVL tree, enforcing a minimum time gap k, and support Rank(t).

## Files
| File | Description |
|---|---|
| `Q1_AVL_Tree_Insertion_Deletion.cpp` | AVL insertion, rotations, traversals and deletion |
| `Q1_Explanation.md` | AVL balancing and complexity |
| `Q2_AVL_Runway_Reservation_Rank.cpp` | AVL order-statistic tree with reservation and rank operations |
| `Q2_Explanation.md` | Predecessor/successor checks, Rank(t) and complexity |

## Compile
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_AVL_Tree_Insertion_Deletion.cpp -o q1
g++ -std=c++17 -Wall -Wextra -pedantic Q2_AVL_Runway_Reservation_Rank.cpp -o q2
```

**Rank convention:** Rank(t) counts reservations with landing time less than or equal to t. A gap exactly equal to k is accepted.
