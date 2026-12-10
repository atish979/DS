# 02 — Stacks and Queues

Small examples showing two important linear data structures and their different processing orders.

## Programs

| Folder / file | Data structure | Main idea |
|---|---|---|
| `Stack/customer_order_stack.cpp` | Stack | Last In, First Out (LIFO); recently cancelled order is displayed first |
| `Queue/customer_order_queue.cpp` | Queue | First In, First Out (FIFO); orders are processed in arrival order |

## Quick revision

- **Stack:** insertion and deletion happen at the top. Common operations: push, pop, peek.
- **Queue:** insertion happens at the rear and deletion happens at the front. Common operations: enqueue, dequeue, front.

## Suggested study order
1. Understand the stack example and trace the `top` index.
2. Understand the queue example and trace `front` and `rear`.
3. Compare the output order for the same input.

These are fixed-size array demonstrations, not dynamic or circular implementations.
