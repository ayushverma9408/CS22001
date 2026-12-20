# Lab 11 — Complete Explanation and Dry Runs

## Q1. Build-Max-Heap and Heap Sort

Initial array: `[42, 19, 67, 8, 53, 31, 90, 14, 26]`.

For a zero-indexed array:
- Parent(i) = floor((i - 1) / 2)
- Left(i) = 2i + 1
- Right(i) = 2i + 2
- Last non-leaf index = floor(n / 2) - 1 = 3.

### Bottom-up heap construction
Call Max-Heapify for indices 3, 2, 1, 0, in that order. A recursive heapify may make more than one swap.

| Operation | Array |
|---|---|
| Initial | [42, 19, 67, 8, 53, 31, 90, 14, 26] |
| Heapify i=3: swap 8 and 26 | [42, 19, 67, 26, 53, 31, 90, 14, 8] |
| Heapify i=2: swap 67 and 90 | [42, 19, 90, 26, 53, 31, 67, 14, 8] |
| Heapify i=1 | [42, 53, 90, 26, 19, 31, 67, 14, 8] |
| Heapify i=0 | [90, 53, 67, 26, 19, 31, 42, 14, 8] |

Resulting max-heap (array level order):
```text
                 90
              /      \\
            53        67
           /  \\     /  \\
         26   19   31   42
        /  \\
      14    8
```

### Heap Sort extraction phase
At each pass, swap the root with the last item in the active heap, shrink the heap by one, then Max-Heapify the root. The sorted suffix is not touched again.

| Pass | After root/last swap | After Max-Heapify |
|---:|---|---|
| 1 | [8,53,67,26,19,31,42,14,90] | [67,53,42,26,19,31,8,14,90] |
| 2 | [14,53,42,26,19,31,8,67,90] | [53,26,42,14,19,31,8,67,90] |
| 3 | [8,26,42,14,19,31,53,67,90] | [42,26,31,14,19,8,53,67,90] |
| 4 | [8,26,31,14,19,42,53,67,90] | [31,26,8,14,19,42,53,67,90] |
| 5 | [19,26,8,14,31,42,53,67,90] | [26,19,8,14,31,42,53,67,90] |
| 6 | [14,19,8,26,31,42,53,67,90] | [19,14,8,26,31,42,53,67,90] |
| 7 | [8,14,19,26,31,42,53,67,90] | [14,8,19,26,31,42,53,67,90] |
| 8 | [8,14,19,26,31,42,53,67,90] | [8,14,19,26,31,42,53,67,90] |

**Final sorted array:** `[8, 14, 19, 26, 31, 42, 53, 67, 90]`.

**Complexity:** Build-Max-Heap O(n); each extraction O(log n); total Heap Sort O(n log n); auxiliary space O(log n) for this recursive heapify implementation (O(1) if iterative heapify is used).

## Q2. Randomized Quick Sort

Initial array: `[11, 22, 33, 44, 55, 66, 77, 88]`.

The question prescribes pivot choices. The implementation uses **Lomuto partition**, moving the chosen pivot to the end, scanning values <= pivot, and placing the pivot at its final index. The listed indices are the chosen indices in the current array before that partition.

| Partition | Range | Chosen pivot | Final pivot index | Array after partition |
|---:|---|---|---:|---|
| 1 | [0,7] | index 4, value 55 | 4 | [11,22,33,44,55,66,77,88] |
| 2 | [0,3] | index 1, value 22 | 1 | [11,22,33,44,55,66,77,88] |
| 3 | [5,7] | index 6, value 77 | 6 | [11,22,33,44,55,66,77,88] |

All remaining recursive ranges contain at most one element, so no further partition is needed.

**Final sorted array:** `[11, 22, 33, 44, 55, 66, 77, 88]`.

**Complexity:** Expected O(n log n), worst-case O(n²); recursion stack expected O(log n), worst-case O(n). Randomization improves expected behavior but does not eliminate the worst case.

## Q3. Merge Sort

Initial array: `[38, 27, 43, 3, 9, 82, 27, 10]`.

Merge Sort divides the array into halves until each subarray has one element, then merges sorted halves. The implementation counts only comparisons between values from the two temporary sorted halves; copying leftover values is not counted as a comparison.

### Merge operations (bottom-up completion order)

| Merge | Values merged | Result in the full array | Comparisons in this merge |
|---:|---|---|---:|
| 1 | [38] + [27] | [27,38,43,3,9,82,27,10] | 1 |
| 2 | [43] + [3] | [27,38,3,43,9,82,27,10] | 1 |
| 3 | [27,38] + [3,43] | [3,27,38,43,9,82,27,10] | 3 |
| 4 | [9] + [82] | [3,27,38,43,9,82,27,10] | 1 |
| 5 | [27] + [10] | [3,27,38,43,9,82,10,27] | 1 |
| 6 | [9,82] + [10,27] | [3,27,38,43,9,10,27,82] | 3 |
| 7 | [3,27,38,43] + [9,10,27,82] | [3,9,10,27,27,38,43,82] | 7 |

**Total comparisons = 1 + 1 + 3 + 1 + 1 + 3 + 7 = 17.**

**Final sorted array:** `[3, 9, 10, 27, 27, 38, 43, 82]`.

**Complexity:** Best/average/worst time O(n log n); auxiliary space O(n) for the temporary arrays.

## Common mistakes
- In a zero-indexed heap, the left child is 2i+1 and right child is 2i+2.
- Build-Max-Heap starts at floor(n/2)-1, not at the last array index.
- During Heap Sort, reduce the heap size after swapping; never heapify the sorted suffix.
- In Quick Sort, distinguish the pivot's chosen index from its final index after partition.
- In Merge Sort, count only actual cross-half element comparisons, not leftover copies.
- Preserve duplicates: Merge Sort output contains both occurrences of 27.

## Viva questions
1. **What is a max-heap?** A complete binary tree where every parent is greater than or equal to its children.
2. **Why bottom-up heap construction is O(n)?** Most nodes are near the leaves and require very little heapify work.
3. **Heap Sort stable?** No, the usual in-place Heap Sort is not stable.
4. **Why is Heap Sort O(n log n)?** There are n-1 extractions and each heapify costs O(log n).
5. **What does randomized Quick Sort randomize?** The pivot choice at each partition.
6. **What is the partition pivot index?** The final position of the pivot after partitioning.
7. **When does Quick Sort reach O(n²)?** When partitions are repeatedly highly unbalanced.
8. **Is Merge Sort stable?** Yes, when equal elements from the left half are taken first.
9. **Why does Merge Sort need O(n) extra space?** To hold temporary arrays while merging.
10. **How many comparisons did this Merge Sort perform?** 17 under the stated element-to-element counting convention.
