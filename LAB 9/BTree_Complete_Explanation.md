# B-Tree Insertion and Deletion — Complete Practical Guide

## Practice question (not an official Lab 9 sheet)

Implement a B-Tree of minimum degree t = 3. Support:
1. Insert distinct integer keys.
2. Search for a key.
3. Display the tree level-wise.
4. Display inorder traversal.
5. Delete a key, handling leaf deletion, internal-node deletion, predecessor/successor replacement, borrowing from either sibling, merging, and root contraction.

## 1. B-Tree properties for t = 3

For a non-root node:
- Minimum keys = t - 1 = 2.
- Maximum keys = 2t - 1 = 5.
- Minimum children for an internal node = t = 3.
- Maximum children = 2t = 6.

The root may have fewer than 2 keys. All leaves are at the same depth. Keys inside each node are sorted.

## 2. Insertion

When inserting:
1. If the key already exists, reject it (this implementation uses distinct keys).
2. Before descending into a full child, split it.
3. A full node has 5 keys. Its middle key moves to the parent; the 2 smaller keys remain in the left node and the 2 larger keys go to a new right node.
4. Continue into the correct non-full child.
5. If the root is full, create a new root and split the old root.

This is the top-down insertion method.

### Small insertion walkthrough (root split)
Insert the first six keys from the practice sequence: 7, 28, 16, 3, 30, 17.

After the first five insertions, the root is full:
`[3 | 7 | 16 | 28 | 30]`

Before inserting 17, split the full root:
- Promote median key 16 to a new root.
- Left child becomes `[3 | 7]`.
- Right child becomes `[28 | 30]`.

Then insert 17 into the correct non-full child:
```text
             [16]
            /    \\
        [3 | 7] [17 | 28 | 30]
```

This illustrates why a full root is split before descending. Later insertions in the complete sequence also cause non-root child splits.

## 3. Deletion — all important cases

Before descending into a child with only the minimum 2 keys, ensure it has enough keys to safely continue.

### Case A: Key is in a leaf
Remove it by shifting later keys one position left.

### Case B: Key is in an internal node
- If the left child has at least t keys, replace the key with its inorder predecessor (largest key in the left subtree), then delete that predecessor.
- Otherwise, if the right child has at least t keys, replace it with its inorder successor (smallest key in the right subtree), then delete that successor.
- If both adjacent children have only t-1 keys, merge left child + separator key + right child, then continue deletion in the merged node.

### Case C: Key is not in the current node
Before descending into the selected child, make sure it has at least t keys:
- Borrow from the left sibling if it has at least t keys.
- Otherwise borrow from the right sibling if it has at least t keys.
- If neither sibling can lend, merge with an adjacent sibling and pull the separating parent key down.

### Case D: Root becomes empty
If the root has no keys after deletion:
- If it is a leaf, the tree becomes empty.
- Otherwise, its only remaining child becomes the new root. This reduces the tree height by one.

## 4. Worked sequence that exercises every major case

Use minimum degree t = 3.

Insert these keys in this exact order:

`7, 28, 16, 3, 30, 17, 27, 26, 15, 31, 13, 22, 1, 24, 19, 12, 35, 6, 32, 25, 29, 20, 21, 4, 34, 9, 8, 11, 18, 33, 14, 10, 2, 5, 23`

Then delete in this exact order:

`6, 25, 17, 1, 14, 4, 30, 27, 11, 34, 31, 5, 33, 29, 16, 12, 8, 15, 20, 9, 19, 18, 24, 23, 13, 22, 28, 26, 2, 10, 35, 32, 21, 3, 7`

The following selected deletions demonstrate the major cases (a deletion can trigger a rebalancing step before the actual key is removed):

| Delete key | Case demonstrated |
|---:|---|
| 6 | Delete directly from a leaf |
| 25 | Borrow/rotate a key from the left sibling before descending |
| 14 | Borrow/rotate a key from the right sibling before descending |
| 1 | Merge siblings before descending into a minimum-size child |
| 27 | Delete an internal key using its inorder predecessor |
| 31 | Delete an internal key using its inorder successor |
| 26 | Delete an internal key by merging its two minimum-size children |
| 29, 35, and eventually 7 | Root contraction occurs as the tree height decreases; deleting the final key makes the tree empty |

The full deletion sequence also repeats several of these cases, so you can observe them more than once.

The exact intermediate shape depends on the insertion order; use the order above if reproducing the walkthrough.

## 5. Complexity

For a B-Tree with n keys and minimum degree t:
- Search: O(log n).
- Insert: O(log n).
- Delete: O(log n).
- Inorder traversal: O(n).
- Level-order display: O(n).

The height is O(log n), because each internal node has multiple children and all leaves remain at the same depth.

## 6. Common mistakes
- Forgetting to move the median key to the parent during a split.
- Shifting child pointers incorrectly while splitting or merging.
- Borrowing a key without rotating the parent separator.
- Forgetting to move the corresponding child pointer when borrowing in an internal B-Tree.
- Merging without pulling the parent separator down.
- Forgetting to shrink the root when it becomes empty.
- Confusing predecessor (maximum of left subtree) with successor (minimum of right subtree).

## 7. Viva questions
1. Why is a B-Tree called a multiway search tree?
2. What is the maximum number of keys in a node of minimum degree t?
3. Why are all leaves at the same level?
4. What happens when a node overflows during insertion?
5. What is the difference between borrowing and merging during deletion?
6. Define inorder predecessor and successor.
7. Why can the root have fewer keys than other nodes?
8. What is root contraction?
9. Why are B-Trees useful for databases and file systems?
