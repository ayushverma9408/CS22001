# Lab 9 Preparation — B-Tree Insertion and Deletion

**Course context:** Data Structures and Algorithms Laboratory (CS22001)  
**Topic:** B-Tree  
**Language:** C++17  
**Note:** These are practice templates prepared because the official Lab 9 question sheet has not yet been provided.

## Files

| File | Description |
|---|---|
| `BTree_Insertion_Deletion.cpp` | Menu-driven B-Tree using minimum degree t = 3 (up to 5 keys / 6 children per node) |
| `BTree_Order_5.cpp` | Menu-driven B-Tree of order 5 (up to 4 keys / 5 children per node) |
| `BTree_Complete_Explanation.md` | Both practice questions, properties, insertion/deletion concepts, complexities and viva questions |

## Important: two different conventions

- **Minimum degree t = 3:** maximum keys = 2t - 1 = 5; maximum children = 2t = 6.
- **Order m = 5:** maximum children = 5; maximum keys = m - 1 = 4; minimum keys in a non-root node = 2.

Do not treat these as the same B-Tree configuration.

## Compile

For minimum degree t = 3:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic BTree_Insertion_Deletion.cpp -o btree
./btree
```

For order 5:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic BTree_Order_5.cpp -o btree5
./btree5
```

Both programs support insertion, deletion, search, level-wise display and inorder traversal.

## Practice sequence — minimum degree t = 3

Insertion:
`7, 28, 16, 3, 30, 17, 27, 26, 15, 31, 13, 22, 1, 24, 19, 12, 35, 6, 32, 25, 29, 20, 21, 4, 34, 9, 8, 11, 18, 33, 14, 10, 2, 5, 23`

Deletion:
`6, 25, 17, 1, 14, 4, 30, 27, 11, 34, 31, 5, 33, 29, 16, 12, 8, 15, 20, 9, 19, 18, 24, 23, 13, 22, 28, 26, 2, 10, 35, 32, 21, 3, 7`

## Practice sequence — order 5

Insertion:
`10, 20, 5, 6, 12, 30, 7, 17, 3, 4, 2, 8, 9, 11, 13, 14, 15, 16, 18, 19, 21, 22, 23, 24, 25`

Deletion:
`6, 13, 20, 10`

See `BTree_Complete_Explanation.md` for the question statements and rules for each convention.
