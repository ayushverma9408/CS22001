# Q2 — Insertion and Deletion in a Doubly Linked List

A doubly linked-list node has three fields: data, a pointer to the previous node, and a pointer to the next node.

## Insertion at position
1. Validate that the 1-based position is from 1 through length+1.
2. Create the new node.
3. If inserting at the head, connect the new node to the old head and update the old head's `prev`.
4. Otherwise, reach the node before the insertion position and update the four relevant links.

## Deletion at position
1. Validate that the position is from 1 through length.
2. Traverse to the target node.
3. Connect its previous node to its next node.
4. If deleting the head, move head to the next node.
5. Update the next node's `prev`, then delete the target node.

Both operations take O(n) time in this implementation because locating and validating a position requires traversal. They use O(1) auxiliary space.
