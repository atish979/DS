# AI-Based Job Recruitment Platform

## Overview
A console-based C++ candidate management program. It stores candidate profiles, supports record operations, prints tree traversal reports, and ranks candidates using their skill and interview scores.

## Data Structures Used

| Data structure | How it is used |
|---|---|
| **Binary Search Tree (BST)** | Stores candidate records using the unique Candidate ID as the key. |
| **Max-Heap (Priority Queue)** | Ranks candidates by combined skill score and interview score. The highest total score is shown first. |
| **Queue** | Supports level-order traversal and is also used to visit BST records when building the ranking heap. |

## Tree Traversals
The candidate BST supports:
- **Preorder** – Root, Left, Right
- **Inorder** – Left, Root, Right (candidate IDs in ascending order)
- **Postorder** – Left, Right, Root
- **Level-order** – Visits nodes level by level

## Main Operations
- Add a candidate with ID, name, role, skill score, and interview score.
- Update and remove candidate records.
- Search by Candidate ID.
- Generate candidate reports using all four traversals.
- Rank candidates by the sum of skill and interview scores.

## Source File
`ai_job_recruitment.cpp`

## Compile and Run
```bash
g++ ai_job_recruitment.cpp -o recruitment
./recruitment
```

## Notes
Despite the project title, this implementation does not use an AI or machine-learning model. Candidate ranking is currently a score-based priority-queue operation.
