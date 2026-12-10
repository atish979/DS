# Smart File and Folder Management System

## Overview
A console-based C++ program that manages a hierarchical folder structure, file records, and high-priority tasks.

## Data Structures Used

| Data structure | How it is used |
|---|---|
| **General Tree (N-ary Tree)** | Represents the directory structure. Each folder can contain multiple child folders. |
| **Binary Search Tree (BST)** | Stores file records ordered by file name, allowing file search, insertion, deletion, and sorted listing. |
| **Max-Heap (Priority Queue)** | Stores system tasks by priority. A larger priority number is processed first. |

## Tree Traversals
The file BST supports:
- **Preorder** – Root, Left, Right
- **Inorder** – Left, Root, Right (displays file names in sorted order)
- **Postorder** – Left, Right, Root
- **Level-order** – Visits nodes level by level using a queue

## Main Operations
- Create and delete folders (including a folder's subfolders).
- Display the directory tree.
- Add or update, search, delete, and list file records.
- Display all four BST traversals.
- Add priority tasks and process the highest-priority task.

## Source File
`smart_file_folder_management.cpp`

## Compile and Run
```bash
g++ smart_file_folder_management.cpp -o file_manager
./file_manager
```

## Notes
This is an in-memory learning project. Folder names are searched recursively, and file names are used as BST keys.
