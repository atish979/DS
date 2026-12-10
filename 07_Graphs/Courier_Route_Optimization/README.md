# Courier Delivery Route Optimization System

## Overview
A console-based C++ graph program that models delivery locations and the roads between them. It finds reachable locations, minimum-distance routes, and a minimum-cost road network.

## Data Structures Used

| Data structure | How it is used |
|---|---|
| **Weighted Undirected Graph** | Represents delivery locations as vertices and roads as weighted edges. |
| **Adjacency Matrix** | Stores the distance between every pair of locations. |
| **Queue** | Supports BFS to find all locations reachable from a starting location. |
| **Disjoint Set Union (DSU)** | Used by Kruskal's algorithm to detect cycles and join connected components. |
| **Vectors and Edge List** | Store graph weights, visited state, distances, parent links, and the sorted edges for Kruskal's algorithm. |

## Graph Algorithms Used
- **BFS (Breadth-First Search):** Finds and displays all locations reachable from a starting point.
- **Dijkstra's Algorithm:** Finds the shortest route between two locations when road weights are non-negative.
- **Kruskal's Algorithm:** Builds a minimum spanning tree by selecting edges in increasing weight order and using DSU to avoid cycles.

## Main Operations
- Add a road and its distance.
- Display reachable locations from a chosen starting point.
- Find the shortest delivery route between two locations.
- Find a minimum-cost transportation network using Kruskal's algorithm.

## Source File
`courier_route_optimization.cpp`

## Compile and Run
```bash
g++ courier_route_optimization.cpp -o courier
./courier
```

## Notes
The graph is undirected and stored as an adjacency matrix. Dijkstra's algorithm requires non-negative edge weights. Kruskal's algorithm reports if the graph is disconnected and cannot form one spanning tree.
