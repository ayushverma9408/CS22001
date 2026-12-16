# Q1 — Reverse an Array in Groups of Size k

## Logic
1. Read n, the n array elements, and k at runtime.
2. Process blocks beginning at indices 0, k, 2k, ...
3. For each block, use left = i and right = min(i+k-1, n-1).
4. Swap the endpoints and move inward until they meet.
5. The min operation includes a shorter final block automatically.

## Example
Input array: 1 2 3 4 5 6 7 8 9 10, k = 3  
Groups: [1 2 3] [4 5 6] [7 8 9] [10]  
Output: 3 2 1 6 5 4 9 8 7 10

## Complexity
- Time: O(n), since each element is processed once.
- Extra space: O(1), excluding the input array.

## Edge cases
- k = 1: array remains unchanged.
- k >= n: the entire array is reversed.
- n not divisible by k: reverse the final shorter group too.
