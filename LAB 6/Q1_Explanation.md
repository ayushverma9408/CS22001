# Q1 — Binary Search Tree: Construction, Traversals and Height

## Approach
- Insert each distinct key into the BST: smaller keys go left; larger keys go right.
- In-order traversal visits Left, Root, Right.
- Pre-order traversal visits Root, Left, Right.
- Post-order traversal visits Left, Right, Root.
- The height is measured in **edges**, as specified in the assignment. A leaf has height 0 and an empty tree has height -1.

The program asks for at least 18 keys and ignores duplicates by asking for a replacement.

## Example
Input keys (18): `50 30 70 20 40 60 80 10 25 35 45 55 65 75 90 5 15 95`

In-order: `5 10 15 20 25 30 35 40 45 50 55 60 65 70 75 80 90 95`

In-order traversal of a BST with distinct keys is always sorted in ascending order.

## Complexity
Let n be the number of nodes and h the tree height.
- One insertion: O(h); worst case O(n).
- Building the tree: average O(n log n) for suitably balanced insertion orders; worst case O(n²).
- Each traversal: O(n) time.
- Height calculation: O(n) time.
- Auxiliary recursion space: O(h).

## Common mistakes
- Confusing traversal orders.
- Reporting the number of nodes on the longest path instead of the number of edges.
- Assuming every BST is balanced; insertion order changes its shape and height.
