# Q2 — Circular Linked List Water Tank System

Each node stores a tank ID, water level in litres, and next pointer. A tail pointer is maintained; tail->next is the head.

- **Create:** Insert each new node after tail and move tail to the new node. The list remains circular.
- **Update:** Start at head and use a do-while traversal so that the head is checked and the loop stops after returning to it.
- **Minimum:** Initialize the minimum pointer to head, traverse the circular list once, and update the pointer whenever a lower water level is found.

The minimum search is O(n) time and O(1) auxiliary space. It visits each node exactly once.
