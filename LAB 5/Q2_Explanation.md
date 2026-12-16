# Q2 — Min-Priority Queue Using a Linked List

## Idea
A priority queue serves elements according to priority rather than arrival time. Here, a smaller integer means higher priority.

The linked list is maintained in ascending order:
- Head contains the minimum value (highest priority).
- Tail contains the maximum value (lowest priority).

## Operations
1. **Enqueue(x):** create a node and insert it at the correct sorted position. Equal values are inserted after existing equal values.
2. **Dequeue():** remove the head node, which has the highest priority (smallest value).
3. **Find Minimum:** read the head value.
4. **Find Maximum:** traverse to the last node and read its value.

## Complexity
| Operation | Time |
|---|---:|
| Enqueue | O(n) |
| Dequeue | O(1) |
| Find Minimum | O(1) |
| Find Maximum | O(n) |
| Display | O(n) |

Space: O(n) for n linked-list nodes.

## Example
Enqueue 30, 10, 20. The list becomes:

`10 -> 20 -> 30 -> NULL`

- Find Minimum: 10 (highest priority)
- Find Maximum: 30 (lowest priority)
- Dequeue removes 10.

## Common mistakes
- Removing the tail instead of the head for a min-priority queue.
- Assuming the largest value has highest priority; this assignment explicitly says smaller value means higher priority.
- Forgetting to handle an empty list before dequeue or finding min/max.
- Losing the remainder of the list when inserting at the head.
