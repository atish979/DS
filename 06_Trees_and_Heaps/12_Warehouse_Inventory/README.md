# Smart Warehouse Inventory System

## Overview
A console-based C++ inventory program that stores product records by Product ID and manages urgent restocking requests.

## Data Structures Used

| Data structure | How it is used |
|---|---|
| **Binary Search Tree (BST)** | Stores products ordered by Product ID. It supports insertion/update, searching, and sorted inventory display. |
| **Min-Heap (Priority Queue)** | Manages restocking requests. The product with the smallest current stock quantity is processed first. |
| **Queue** | Supports level-order traversal of the product BST. |

## Tree Traversals
The product BST supports:
- **Preorder** – Root, Left, Right
- **Inorder** – Left, Root, Right (products in ascending Product ID order)
- **Postorder** – Left, Right, Root
- **Level-order** – Visits nodes level by level

## Main Operations
- Add a product or update an existing product.
- Search for a product using Product ID.
- Display the inventory in sorted order.
- Display all four BST traversals.
- Add a restocking request and process the request with the lowest stock quantity.

## Source File
`warehouse_inventory.cpp`

## Compile and Run
```bash
g++ warehouse_inventory.cpp -o warehouse
./warehouse
```

## Notes
This is an in-memory learning project. Restocking requests store the stock quantity at the time the request is added.
