# Q1 — Polynomial Addition using SLL

Each node stores:
- `coeff`: coefficient of the term
- `exp`: exponent of x
- `next`: link to the next term

The list is sorted by decreasing exponent. When inserting a term, traverse until the correct exponent position is reached. If that exponent already exists, add the coefficients. If their sum becomes zero, remove that node. Otherwise, link in a new node.

To add two polynomials, insert every term from both input lists into a fresh result list. This naturally combines matching powers and preserves sorted order.

For the sample:
`(5x^4 + 3x^2 + 1) + (4x^3 - 3x^2 + 2x)`
The `+3x^2` and `-3x^2` terms cancel, leaving:
**5x^4 + 4x^3 + 2x + 1**

Sorted insertion is O(k) per term in the worst case, so constructing the result from m+n terms is O((m+n)^2). The result list uses O(m+n) space.
