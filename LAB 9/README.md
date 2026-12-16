# Lab 9 Preparation — B-Tree Insertion and Deletion

**Course context:** Data Structures and Algorithms Laboratory (CS22001)  
**Topic:** B-Tree  
**Language:** C++17  
**Note:** This is a practice assignment template prepared because the official Lab 9 question sheet has not yet been provided.

## Files
| File | Description |
|---|---|
| `BTree_Insertion_Deletion.cpp` | Menu-driven B-Tree implementation, minimum degree 3 |
| `BTree_Complete_Explanation.md` | Properties, insertion, all deletion cases, worked sequence, complexity and viva |

## Compile
```bash
g++ -std=c++17 -Wall -Wextra -pedantic BTree_Insertion_Deletion.cpp -o btree
./btree
```

The program supports insertion, deletion, search, level-wise display and inorder traversal.

## Worked test sequence
Insertion:
`7, 28, 16, 3, 30, 17, 27, 26, 15, 31, 13, 22, 1, 24, 19, 12, 35, 6, 32, 25, 29, 20, 21, 4, 34, 9, 8, 11, 18, 33, 14, 10, 2, 5, 23`

Deletion:
`6, 25, 17, 1, 14, 4, 30, 27, 11, 34, 31, 5, 33, 29, 16, 12, 8, 15, 20, 9, 19, 18, 24, 23, 13, 22, 28, 26, 2, 10, 35, 32, 21, 3, 7`

The sequence is designed to demonstrate leaf deletion, predecessor/successor replacement, borrowing from both sides, merging, and root contraction.
