# Lab 10 — Complete Explanation: Minimum Spanning Trees

## Source and graph interpretation
The uploaded assignment sheet is headed **Lab No. 9** and dated **06/11/2026**, but it was conducted as **Lab 10**. It is therefore stored in the repository as `LAB 10`.

A spanning tree of a connected undirected graph with V vertices has exactly V - 1 edges. It connects every vertex and contains no cycle. An MST is a spanning tree with the minimum possible sum of edge weights.

## Q1. Prim's Algorithm (start from A)

### Edges from the page 1 graph
`AB(4), BC(3), AD(2), AE(7), BE(6), BF(4), CF(1), CG(8), DE(5), DH(4), EF(2), EH(1), EI(5), FG(6), FI(3), FJ(9), GJ(4), HI(3), IJ(7)`.

### Working
Start with A. Repeatedly choose the unvisited vertex with the smallest key (lightest edge connecting it to the current tree), then update its unvisited neighbours.

| Step | Vertex visited | Edge added | Weight | Running total |
|---:|---|---|---:|---:|
| 1 | A | — | 0 | 0 |
| 2 | D | A-D | 2 | 2 |
| 3 | B | A-B | 4 | 6 |
| 4 | C | B-C | 3 | 9 |
| 5 | F | C-F | 1 | 10 |
| 6 | E | F-E | 2 | 12 |
| 7 | H | E-H | 1 | 13 |
| 8 | I | F-I | 3 | 16 |
| 9 | G | F-G | 6 | 22 |
| 10 | J | G-J | 4 | 26 |

**Visit order:** A, D, B, C, F, E, H, I, G, J.  
**MST edges:** AD(2), AB(4), BC(3), CF(1), FE(2), EH(1), FI(3), FG(6), GJ(4).  
**Total MST weight = 26.**

### Cycle-avoidance answer
There are 19 original edges and a 10-vertex MST contains 9 edges. Therefore, **19 - 9 = 10 edges are excluded**. Prim adds each new vertex using an edge from the current tree to an unvisited vertex, so it never closes a cycle.

## Q2. Kruskal's Algorithm

### Edges from the page 2 graph
`AB(5), BC(9), CD(4), AE(3), AF(2), BE(2), BF(1), EF(2), FG(7), GH(3), CG(8), CH(7), DG(7), DH(5), EI(8), IF(5), FJ(4), JG(9), IJ(6)`.

### Working
Sort edges by non-decreasing weight. Accept an edge only when its endpoints belong to different components. Otherwise reject it because it would create a cycle. The implementation uses Disjoint Set Union (DSU), with path compression and union by size. Ties are ordered alphabetically by endpoints for a reproducible table.

| Edge | Weight | Decision | Reason |
|---|---:|---|---|
| B-F | 1 | Accept | Joins two components |
| A-F | 2 | Accept | Joins A to the component |
| B-E | 2 | Accept | Adds E |
| E-F | 2 | Reject | Would create a cycle |
| A-E | 3 | Reject | Would create a cycle |
| G-H | 3 | Accept | Joins G and H |
| C-D | 4 | Accept | Joins C and D |
| F-J | 4 | Accept | Adds J |
| A-B | 5 | Reject | Would create a cycle |
| D-H | 5 | Accept | Joins two components |
| F-I | 5 | Accept | Adds I |
| I-J | 6 | Reject | Would create a cycle |
| C-H | 7 | Reject | Would create a cycle |
| F-G | 7 | Accept | Connects the two large components |
| D-G | 7 | Reject | Would create a cycle |
| C-G | 8 | Reject | Would create a cycle |
| E-I | 8 | Reject | Would create a cycle |
| B-C | 9 | Reject | Would create a cycle |
| J-G | 9 | Reject | Would create a cycle |

**MST edges:** BF(1), AF(2), BE(2), GH(3), CD(4), FJ(4), DH(5), FI(5), FG(7).  
**Total MST weight = 1 + 2 + 2 + 3 + 4 + 4 + 5 + 5 + 7 = 33.**

### Cycle-avoidance answer
There are 19 original edges and 9 selected MST edges, so **10 edges are excluded**. Each rejected edge has endpoints already connected; adding it would create a cycle.

## Q3. Minimum-cost fiber-optic network

The page 2 and page 3 diagrams show the same graph. Facilities A through J are vertices, and feasible cable routes are weighted edges. The sheet states that weights are in **tens of thousands of dollars**.

Using Kruskal's Algorithm, the MST weight is **33**.

`Minimum cost = 33 × $10,000 = $330,000`.

The nine selected links are BF, AF, BE, GH, CD, FJ, DH, FI, and FG.

## Complexity

Let V be the number of vertices and E the number of edges.

| Algorithm | Time complexity | Extra space |
|---|---|---|
| Prim (linear scan for minimum key, adjacency list) | O(V² + E) | O(V + E) |
| Kruskal (sorting + DSU) | O(E log E) | O(V + E) |

## Common mistakes
- An MST on 10 vertices has 9 edges, not 10.
- In Kruskal, do not accept every low-weight edge; check whether it joins different components.
- In Prim, choose the lightest edge connecting the current tree to an unvisited vertex, not necessarily the globally lightest graph edge.
- Convert Q3's units: multiply the total by $10,000.
- Equal weights can produce different valid MST edge sets, but the minimum total remains the same.

## Viva questions
1. **What is a spanning tree?** A connected, acyclic subgraph containing all vertices.
2. **How many edges does a tree with V vertices have?** V - 1.
3. **What is an MST?** A spanning tree with minimum total edge weight.
4. **Prim vs Kruskal?** Prim grows one tree from a start vertex; Kruskal sorts edges and joins separate components.
5. **How does Kruskal detect cycles?** With Disjoint Set Union (Union-Find).
6. **Why reject an edge?** Its endpoints are already in the same component, so adding it forms a cycle.
7. **Can a graph have multiple MSTs?** Yes, particularly when edge weights tie.
8. **What if the graph is disconnected?** No spanning tree exists; a minimum spanning forest can be found instead.
9. **What is path compression?** It makes nodes point closer to the representative during DSU find operations.
10. **What is Q3's minimum cost?** $330,000.
