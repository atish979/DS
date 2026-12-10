# Airline Route and Flight Management System

## Overview
A console-based C++ graph program that represents airports as vertices and direct flight connections as weighted edges. The edge weight is treated as a flight cost/fare.

## Data Structures Used

| Data structure | How it is used |
|---|---|
| **Weighted Undirected Graph** | Represents airports and the direct connections between them. |
| **Adjacency Matrix** | Stores the fare/weight between each pair of airports. |
| **Queue** | Supports Breadth-First Search (BFS). |
| **Array/Vectors** | Track visited airports, distances, parent links, and selected vertices. |

## Graph Algorithms Used
- **BFS (Breadth-First Search):** Lists connected airports level by level.
- **DFS (Depth-First Search):** Explores connected airports by depth.
- **Dijkstra's Algorithm:** Finds a minimum-total-weight route between two airports when all weights are non-negative.
- **Prim's Algorithm:** Finds a minimum spanning network connecting all airports with minimum total edge weight.

## Main Operations
- Add a flight connection and its fare.
- Explore connected airports using BFS or DFS.
- Find a minimum-cost route between two airports.
- Find the minimum spanning flight network using Prim's algorithm.

## Source File
`airline_route_management.cpp`

## Compile and Run
```bash
g++ airline_route_management.cpp -o airline
./airline
```

## Notes
The graph is currently undirected, so a connection can be traversed in either direction. The program uses edge weights as costs; it does not model flight schedules, seat availability, or real airline booking.
