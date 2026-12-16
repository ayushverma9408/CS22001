# Lab 12 — Complete Explanation and Dry Runs

## Graph representation
The vertices are indexed A=0, B=1, ..., J=9. Neighbours are processed alphabetically. The adjacency lists below are transcribed from the arrows/lines in the supplied PDF diagrams.

## Q1. BFS on the undirected graph

### Undirected edges
`AB, AD, AE, BC, BE, BF, CF, CG, DE, DH, EF, EH, EI, FG, FI, FJ, GJ, HI, IJ`.

### BFS idea
BFS uses a FIFO queue. Mark a vertex visited when it is enqueued, not when it is dequeued. This prevents duplicate enqueues. Starting from A, inspect neighbours in alphabetical order.

### Complete trace
Visited vector is shown in A-to-J order, with 1 = discovered/visited and 0 = not yet discovered. Queue is shown front-to-back. Each row is the state immediately after the named vertex is dequeued and all its neighbours are processed.

| Dequeued | Queue after processing | Visited [A B C D E F G H I J] |
|---|---|---|
| A | [B, D, E] | [1 1 0 1 1 0 0 0 0 0] |
| B | [D, E, C, F] | [1 1 1 1 1 1 0 0 0 0] |
| D | [E, C, F, H] | [1 1 1 1 1 1 0 1 0 0] |
| E | [C, F, H, I] | [1 1 1 1 1 1 0 1 1 0] |
| C | [F, H, I, G] | [1 1 1 1 1 1 1 1 1 0] |
| F | [H, I, G, J] | [1 1 1 1 1 1 1 1 1 1] |
| H | [I, G, J] | [1 1 1 1 1 1 1 1 1 1] |
| I | [G, J] | [1 1 1 1 1 1 1 1 1 1] |
| G | [J] | [1 1 1 1 1 1 1 1 1 1] |
| J | [] | [1 1 1 1 1 1 1 1 1 1] |

**BFS traversal:** `A, B, D, E, C, F, H, I, G, J`.

### BFS spanning tree
The parent of each vertex is the vertex that first discovered it.

- A-B
- A-D
- A-E
- B-C
- B-F
- D-H
- E-I
- C-G
- F-J

The tree has 10 vertices and 9 edges.

### Shortest path A to J
A shortest route is `A → B → F → J` (also `A → E → F → J`). Therefore the minimum distance is **3 edges**. BFS finds shortest paths in an unweighted graph because vertices are explored in non-decreasing distance from the source.

## Q2. DFS on the directed graph

### Directed edges read from the diagram
`A→B, A→E, A→F, B→C, C→D, C→G, D→H, E→B, E→F, E→I, F→B, F→E, F→I, G→D, G→F, G→H, G→J, H→C, I→J, J→F`.

### DFS idea
DFS explores one outgoing path as far as possible before backtracking. The program uses recursion; the recursion call stack is the DFS stack. WHITE means undiscovered, GRAY means currently active, and BLACK means finished. Outgoing neighbours are sorted alphabetically.

### Discovery/finish trace
The recursion stack is listed bottom-to-top (root at the left). A vertex changes WHITE → GRAY when discovered and GRAY → BLACK when finished.

| Event | Recursion stack after event | Newly discovered / finished |
|---|---|---|
| Discover A | [A] | A discovered |
| Discover B | [A,B] | B discovered |
| Discover C | [A,B,C] | C discovered |
| Discover D | [A,B,C,D] | D discovered |
| Discover H | [A,B,C,D,H] | H discovered |
| H→C | [A,B,C,D,H] | Back edge to GRAY C |
| Finish H | [A,B,C,D] | H finished |
| Finish D | [A,B,C] | D finished |
| Discover G | [A,B,C,G] | G discovered |
| G→D | [A,B,C,G] | Cross edge to finished D |
| Discover F | [A,B,C,G,F] | F discovered |
| F→B | [A,B,C,G,F] | Back edge to GRAY B |
| Discover E | [A,B,C,G,F,E] | E discovered |
| E→B, E→F | [A,B,C,G,F,E] | Back edges to active ancestors |
| Discover I | [A,B,C,G,F,E,I] | I discovered |
| Discover J | [A,B,C,G,F,E,I,J] | J discovered |
| J→F | [A,B,C,G,F,E,I,J] | Back edge to GRAY F |
| Finish J, I, E, F | [A,B,C,G] | Return up the recursion |
| G→H, G→J | [A,B,C,G] | Cross edges to finished vertices |
| Finish G, C, B, A | [] | DFS complete |

**DFS discovery order:** `A, B, C, D, H, G, F, E, I, J`.

### Edge classification
For this DFS run:
- **Tree edges:** A→B, B→C, C→D, D→H, C→G, G→F, F→E, E→I, I→J.
- **Back edges:** H→C, F→B, E→B, E→F, J→F. A back edge points to an ancestor that is still GRAY.
- **Cross edges:** G→D, G→H, G→J. These point to vertices in already completed branches.

A **directed cycle exists**. For example, `C → D → H → C` is a directed cycle; DFS detects it when H→C reaches a GRAY ancestor.

## Complexity

For V vertices and E edges, using adjacency lists:
- BFS: O(V + E) time, O(V) auxiliary space.
- DFS: O(V + E) time, O(V) auxiliary space (visited/color arrays and recursion stack).

## Common mistakes
- In BFS, mark visited at enqueue time, otherwise the same vertex may enter the queue repeatedly.
- Alphabetical tie-breaking applies to the order in which each adjacency list is explored.
- BFS tree edges are discovery edges only; not every graph edge belongs to the tree.
- For directed DFS, follow arrow direction only.
- A back edge goes to a GRAY ancestor; an edge to a BLACK vertex is not a back edge.
- A directed cycle is confirmed by a back edge in DFS.

## Viva questions
1. **Which data structure does BFS use?** Queue (FIFO).
2. **Which data structure does iterative DFS use?** Stack (LIFO); recursive DFS uses the call stack.
3. **Why is BFS shortest-path optimal in an unweighted graph?** It explores vertices layer by layer in increasing edge distance.
4. **When should BFS mark a vertex visited?** When enqueuing it.
5. **What is a BFS tree?** The tree of discovery edges from the BFS source.
6. **What do WHITE, GRAY and BLACK mean in DFS?** Undiscovered, active, and finished.
7. **What is a back edge?** An edge from a vertex to an ancestor currently on the DFS stack.
8. **What does a back edge indicate in a directed graph?** A directed cycle.
9. **What is a cross edge?** An edge between DFS branches where neither endpoint is an ancestor of the other.
10. **What are the complexities of BFS and DFS with adjacency lists?** O(V+E) time and O(V) auxiliary space.
