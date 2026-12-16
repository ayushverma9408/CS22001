# CS223 — Data Structures and Algorithm Laboratory
## Lab 3 | B.Tech. CSE, 3rd Semester, Section A | 14/08/2026

This folder contains the C++ solutions for both programming questions.

### Q1. Polynomial Addition using a Singly Linked List
Add two polynomials using nodes containing a coefficient and exponent. Terms are maintained in descending exponent order, equal exponents are combined, and zero-coefficient terms are removed.

**Sample input**
```text
3
5 4
3 2
1 0
3
4 3
-3 2
2 1
```
**Expected result:** `Pres = 5x^4 + 4x^3 + 2x + 1`

Compile:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_Polynomial_Addition_SLL.cpp -o q1
./q1
```

Worst-case time for building the result with sorted linked-list insertion is O((m+n)^2), where m and n are the term counts. Result storage is O(m+n).

### Q2. Insertion and Deletion in a Doubly Linked List
The program supports insertion and deletion at any valid **1-based position**, including the beginning and end. It updates both `prev` and `next` pointers and handles an empty list.

Compile:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q2_Doubly_Linked_List_Insert_Delete.cpp -o q2
./q2
```

Each operation takes O(n) time in this implementation because it validates the position and traverses the list; auxiliary space is O(1).

### Files
- `Q1_Polynomial_Addition_SLL.cpp`
- `Q2_Doubly_Linked_List_Insert_Delete.cpp`
- `README.md`
