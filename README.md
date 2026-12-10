# Data Structures & Algorithms in C++

A structured C++ learning repository for studying Data Structures and Algorithms (DSA), practicing implementations, and revising concepts quickly.

## Repository roadmap

| Folder | Topic | What to find here |
|---|---|---|
| [01 Arrays and Basics](01_Arrays_and_Basics/) | Arrays and introductory programs | Student display, library records, array-based library menu |
| [02 Stacks and Queues](02_Stacks_and_Queues/) | Linear data structures | Stack (LIFO) and Queue (FIFO) examples |
| [03 Searching](03_Searching/) | Searching algorithms | Linear search examples using library and student records |
| [04 Sorting](04_Sorting/) | Sorting algorithms | Bubble sort examples for book IDs and student marks |
| [05 Linked Lists](05_Linked_Lists/) | Dynamic linear structures | Linked-list notes and management-system applications |
| [06 Trees and Heaps](06_Trees_and_Heaps/) | Non-linear structures | Tree, BST, heap, priority queue, and tree traversals |
| [07 Graphs](07_Graphs/) | Graphs and graph algorithms | BFS, DFS, Dijkstra, Prim, and Kruskal projects |

## Find a concept quickly

- **Stack:** `02_Stacks_and_Queues/Stack/`
- **Queue:** `02_Stacks_and_Queues/Queue/`
- **Linear Search:** `03_Searching/`
- **Bubble Sort:** `04_Sorting/`
- **Linked List theory and examples:** `05_Linked_Lists/Concepts/README.md`
- **Linked List applications:** `05_Linked_Lists/Applications/`
- **BST and Heap:** `06_Trees_and_Heaps/`
- **BFS and DFS:** `07_Graphs/`
- **Shortest path:** `07_Graphs/` (Dijkstra projects)
- **Minimum spanning tree:** `07_Graphs/` (Prim and Kruskal projects)

## How each topic is organized

Each topic folder contains:
- A focused location for its C++ source files.
- A README explaining the data structure or algorithm and listing the programs.
- Project-level README files for larger applications.

## Compile and run

Compile one source file at a time:

```bash
g++ path/to/program.cpp -std=c++17 -Wall -Wextra -o program
./program
```

On Windows, run the generated executable:

```powershell
.\program.exe
```

Every application has its own `main()`, so do not compile all repository source files into one executable together.

## Learning approach

1. Read the topic README first.
2. Understand the data structure and its operations.
3. Open the smallest example and trace it manually.
4. Run the program with your own input.
5. Study the larger application after understanding the basics.
6. Review time complexity and edge cases.

## Language and scope

- Primary language: **C++**
- Focus: Data structures, algorithms, and practical console-based projects.
- This is an evolving learning repository. Some programs are introductory exercises and others are larger demonstrations; check each project README for its exact scope.

---
Maintained as a personal DSA study and practice collection.
