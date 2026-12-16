# Lab 5 — Queues and Priority Queues

**Course:** Data Structures and Algorithm (CS223)  
**Programme:** B.Tech. CSE, 3rd Semester, Section A  
**Date:** 28/08/2026  
**Language:** C++17

## Questions
1. Implement a circular queue using an array with Enqueue, Dequeue, Is Full and Is Empty.
2. Implement a min-priority queue using a linked list with Enqueue, Dequeue, Find Maximum and Find Minimum.

## Files
| File | Description |
|---|---|
| `Q1_Circular_Queue_Array.cpp` | Menu-driven circular queue |
| `Q1_Explanation.md` | Logic, operations, edge cases and complexity |
| `Q2_Min_Priority_Queue_Linked_List.cpp` | Sorted linked-list min-priority queue |
| `Q2_Explanation.md` | Logic, sample, edge cases and complexity |

## Compile
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_Circular_Queue_Array.cpp -o q1
g++ -std=c++17 -Wall -Wextra -pedantic Q2_Min_Priority_Queue_Linked_List.cpp -o q2
```

The circular queue has a fixed capacity of 5. The min-priority queue serves the smallest integer first.
