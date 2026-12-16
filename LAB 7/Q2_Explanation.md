# Q2 — Runway Reservation with AVL Tree and Rank(t)

## Data structure
Use an **AVL order-statistic tree**. Each node stores:
- `key`: reserved landing time.
- `ht`: AVL height, for balancing.
- `sz`: number of nodes in its subtree, for rank queries.

The tree is ordered by landing time and remains height-balanced.

## Reserve a time t
Search for t while tracking its in-order predecessor and successor. If either existing neighbour is less than k minutes away, reject the reservation. Otherwise insert t and rebalance the AVL tree. Only the immediate predecessor and successor need checking because all times are sorted.

## Remove a landed time
Search for the exact time, delete it, and rebalance the tree. Subtree sizes and heights are updated during rotations and on the path back from recursion.

## Rank(t)
Here Rank(t) means the number of reserved landing times **less than than or equal to t**.

At each node:
- If t is smaller than the node key, move left.
- Otherwise add `size(left) + 1` to the answer and move right.

This takes O(log n) time in an AVL tree.

## Complexity
| Operation | Time |
|---|---:|
| Reserve (predecessor/successor search + insert) | O(log n) |
| Delete landed time | O(log n) |
| Rank(t) | O(log n) |
| Display all reservations | O(n) |

Space: O(n) for n reservations.

## Boundary convention
A gap exactly equal to k is allowed; a gap smaller than k is rejected. The implementation uses double-valued times for the assignment's continuous-time model. In a production system, integer time units (such as milliseconds) are usually safer than floating-point equality.
