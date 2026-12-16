# Q1 — Circular Queue Using an Array

## Idea
A circular queue treats the array as a ring. When the rear reaches the final index, the next insertion can wrap to index 0 if that position is free.

This implementation uses:
- `front`: index of the first element.
- `rear`: index of the last element.
- `cnt`: current number of elements.

The count distinguishes full and empty states unambiguously.

## Operations
- **Enqueue:** if full, report overflow; otherwise advance rear circularly and insert.
- **Dequeue:** if empty, report underflow; otherwise remove the front element and advance front circularly.
- **Is Full:** true when count equals array capacity.
- **Is Empty:** true when count is zero.

<LearningViz type_id="ARRAY_QUEUE_FRONT_REAR" initial_values={{"mode":"circular"}} />

## Complexity
| Operation | Time |
|---|---:|
| Enqueue | O(1) |
| Dequeue | O(1) |
| Is Full | O(1) |
| Is Empty | O(1) |
| Display | O(n) |

Space: O(capacity), with a fixed array of 5 elements in this program.

## Important edge cases
- Dequeue from an empty queue.
- Enqueue into a full queue.
- Dequeue the final remaining element; the implementation resets front and rear.
- Wrap-around after rear reaches the final array index.
