# CS22001 — Lab 2
**B.Tech. CSE, 3rd Semester, Section A**  
**Date:** 07/08/2026

## Q1. Deletion operations in a Singly Linked List
The program supports:
1. Delete the first node.
2. Delete the last node.
3. Delete the node immediately before the first node containing the given value `NUM`.

It handles empty lists, one-node lists, missing values, and the case where NUM is at the head.

**Complexity:** Beginning deletion O(1); end deletion O(n); deletion before a given value O(n). Auxiliary space O(1).

Compile and run:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_SLL_Deletion.cpp -o q1
./q1
```

## Q2. Circular Linked List — Water Tank Management
Each circular-list node stores `tankID`, `waterLevel` (litres), and `next`. The program creates the list, updates a tank by ID, displays all tanks, and finds the minimum water level using exactly one complete traversal.

**Complexity:** Creating n tanks O(n) with a tail pointer; update O(n); minimum search O(n) time and O(1) extra space. The minimum search visits every node exactly once.

Compile and run:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q2_Circular_Water_Tank.cpp -o q2
./q2
```

## Files
- `Q1_SLL_Deletion.cpp`
- `Q2_Circular_Water_Tank.cpp`
- `Q1_Explanation.md`
- `Q2_Explanation.md`
