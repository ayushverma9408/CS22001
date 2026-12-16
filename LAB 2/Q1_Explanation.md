# Q1 — SLL Deletion

A singly linked-list node stores data and a pointer to its successor.

- **Beginning:** Move head to head->next, then delete the old head. This is O(1).
- **End:** Traverse to the second-last node, detach the last node, and delete it. This is O(n).
- **Before NUM:** Keep three pointers (previous-previous, previous, current). Stop when current contains NUM, bypass previous, and delete it. Special handling is needed when NUM is at the head or second node. This is O(n).

The program treats NUM as the first matching data item when duplicates exist. Invalid or impossible deletion requests leave the list unchanged.
