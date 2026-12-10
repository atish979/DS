# Smart City Road Navigation and Connectivity System

## Overview
A console-based C++ graph program that models city locations and the roads connecting them. Road costs are represented by non-negative weights.

## Data Structures Used

| Data structure | How it is used |
|---|---|
| **Weighted Undirected Graph** | Represents locations as vertices and roads as edges. |
| **Adjacency Matrix** | Stores the road cost between every pair of locations. |
| **Queue** | Supports Breadth-First Search (BFS). |
| **Array/Vectors** | Track visited vertices, distances, parents, and selected vertices in graph algorithms. |

## Graph Algorithms Used
- **BFS (Breadth-First Search):** Explores connected locations level by level.
- **DFS (Depth-First Search):** Explores a path as far as possible before backtracking.
- **Dijkstra's Algorithm:** Finds a minimum-cost route between a source and destination for non-negative road costs.
- **Prim's Algorithm:** Builds a minimum spanning tree connecting all locations with minimum total road cost.

## Main Operations
- Add a road with a cost.
- Display the road network.
- Explore connected locations using BFS or DFS.
- Find the shortest route using Dijkstra's algorithm.
- Find the minimum-cost connecting network using Prim's algorithm.

## Source File
`smart_city_navigation.cpp`

## Compile and Run
```bash
g++ smart_city_navigation.cpp -o city_navigation
./city_navigation
```

## Notes
The graph is undirected and stored as an adjacency matrix. Dijkstra's algorithm requires non-negative edge weights. Prim's algorithm reports when the graph is disconnected.
