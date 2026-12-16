# Lab 10 — Minimum Spanning Trees (CS22001)

**Source sheet:** headed “Lab No. 9”, dated 06/11/2026. This assignment was conducted as **Lab 10**, so it is stored here as `LAB 10`.

| Question | Topic | Implementation |
|---|---|---|
| Q1 | Prim's MST, starting at A | `Q1_Prims_MST.cpp` |
| Q2 | Kruskal's MST with sorted-edge accept/reject decisions | `Kruskals_MST_Q2_Q3.cpp` |
| Q3 | Minimum-cost fiber-optic network using the same graph as Q2 | `Kruskals_MST_Q2_Q3.cpp` |

## Compile and run
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_Prims_MST.cpp -o prim
./prim

g++ -std=c++17 -Wall -Wextra -pedantic Kruskals_MST_Q2_Q3.cpp -o kruskal
./kruskal
```

## Verified results
- **Q1:** visit order `A, D, B, C, F, E, H, I, G, J`; MST weight **26**; 9 selected and 10 excluded edges.
- **Q2:** MST weight **33**; 9 selected and 10 excluded edges.
- **Q3:** minimum installation cost = 33 units of $10,000 = **$330,000**.

See [Explanation.md](./Explanation.md) for the edge lists, dry runs, cycle analysis, complexity, and viva questions.
