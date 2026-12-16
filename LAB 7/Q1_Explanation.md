# Q1 — AVL Tree Insertion, Traversal and Deletion

## Given keys
`52, 27, 9, 47, 65, 68, 66, 36, 48, 5, 39, 15, 29, 51, 75`

The program inserts these keys in the given order into an AVL tree. After each insertion, it updates node heights and restores balance using LL, RR, LR or RL rotations.

## Traversals
- Pre-order: Root, Left, Right.
- Post-order: Left, Right, Root.

After displaying both traversals, the program deletes key 48. If a node has two children, deletion replaces it with its in-order successor, then rebalances each affected ancestor. Finally, it displays the new pre-order traversal.

## Complexity
- Search/insert/delete: O(log n) in an AVL tree.
- Pre-order/post-order traversal: O(n).
- Auxiliary recursion space: O(log n) for balanced-tree operations and O(h) for traversal.

## Important points
- Balance factor = height(left subtree) − height(right subtree).
- Every node must have balance factor -1, 0 or +1 after an operation.
- Deletion may require rebalancing at multiple ancestors.
