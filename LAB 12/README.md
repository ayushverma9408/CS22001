# Lab 12 — Graph Traversal: BFS and DFS

**Course:** CS22001 | **Date:** 20/11/2026 | **B.Tech. CSE, 3rd Semester, Section A**

| Question | Topic | Source file |
|---|---|---|
| Q1 | BFS of the given undirected graph, queue/visited trace, BFS tree and shortest path A to J | `Q1_BFS_Undirected_Graph.cpp` |
| Q2 | DFS of the given directed graph, recursion-stack/visited trace and edge classification | `Q2_DFS_Directed_Graph.cpp` |

## Compile and run
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_BFS_Undirected_Graph.cpp -o bfs
./bfs

g++ -std=c++17 -Wall -Wextra -pedantic Q2_DFS_Directed_Graph.cpp -o dfs
./dfs
```

## Key results
- Q1 BFS order: `A B D E C F H I G J`
- Q1 shortest path length from A to J: **3 edges** (for example A-B-F-J).
- Q2 DFS discovery order: `A B C D H G F E I J`
- Q2 includes tree, back and cross edges; a directed cycle exists.

See [Explanation.md](./Explanation.md) for graph edges, complete traces, tree, edge classification, complexity and viva questions.
