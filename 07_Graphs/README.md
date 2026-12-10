# 07 — Graphs

Graph-based projects that represent locations as vertices and connections as weighted edges.

## Projects

| Project | Algorithms |
|---|---|
| [13 — Smart City Road Navigation](13_Smart_City_Navigation/) | BFS, DFS, Dijkstra, Prim |
| [14 — Airline Route Management](14_Airline_Route_Management/) | BFS, DFS, Dijkstra, Prim |
| [15 — Courier Route Optimization](15_Courier_Route_Optimization/) | BFS, Dijkstra, Kruskal |

## Quick algorithm guide

- **BFS:** explores a graph level by level, using a queue.
- **DFS:** explores deeply before backtracking, commonly using recursion or a stack.
- **Dijkstra:** finds shortest paths when edge weights are non-negative.
- **Prim:** grows a minimum spanning tree one vertex at a time.
- **Kruskal:** builds a minimum spanning tree by considering edges in increasing weight order; this project uses Disjoint Set Union (DSU).

## Important
The current graph projects use weighted undirected graphs represented by adjacency matrices. Review each project README for its specific graph model and assumptions.
