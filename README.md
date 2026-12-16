# CS22001 — Data Structures and Algorithms Laboratory
B.Tech. CSE | 3rd Semester

Solutions are maintained lab-wise. **C++17 is the standard for Lab 2 onward**; each programming question has its own source file, explanation, and lab-level README.

## Lab index

| Lab | Topics | Status |
|---|---|---|
| [Lab 1](./LAB%201) | Introductory algorithms, sorting and linked-list exercises | Existing C source files retained |
| [Lab 2](./LAB%202) | SLL deletion; circular linked-list water tank system | C++ solutions added |
| [Lab 3](./LAB%203) | Polynomial addition using SLL; doubly linked-list insertion/deletion | C++ solutions added |
| [Lab 4](./LAB%204) | Infix-to-postfix conversion; postfix evaluation | C++ solutions added |
| [Lab 5](./LAB%205) | Circular queue; min-priority queue using linked list | C++ solutions added |
| [Lab 6](./LAB%206) | BST traversals and height; runway reservation using ordered set | C++ solutions added |
| [Lab 7](./LAB%207) | AVL insertion/deletion; AVL runway reservations with Rank(t) | C++ solutions added |
| [Lab 8](./LAB%208) | Array reversal in groups; real eigenvalues using shifted QR algorithm | C++ solutions added |
| [Lab 9](./LAB%209) | B-Tree insertion, deletion, borrowing, merging and root contraction | Practice template added; confirm with official sheet |
| [Lab 10](./LAB%2010) | Minimum Spanning Trees: Prim's and Kruskal's Algorithms; minimum-cost network | C++ solutions and explanations added ||
| [Lab 11](./LAB%2011) | Heap Sort, Randomized Quick Sort and Merge Sort | C++ solutions and detailed traces added |
| [Lab 12](./LAB%2012) | BFS on an undirected graph; DFS and edge classification on a directed graph | C++ solutions and detailed traversal traces added |\n| Labs 13 onward | To be added from the original lab sheets | Pending source questions |

## Compile a C++ solution
```bash
g++ -std=c++17 -Wall -Wextra -pedantic path/to/file.cpp -o program
./program
```

## Repository conventions
- One independent `.cpp` file per question.
- Each lab folder contains its own `README.md`.
- Explanation files describe the approach, edge cases, and time/space complexity.
- Original Lab 1 C files are retained as submitted; new solutions from Lab 2 onward use C++17.
