# Swift-Load Logistics — DSA Final Assignment

**Unit 19: Data Structures & Algorithms**
**Academic Year 2025–2026 | Spring Semester**
**Tutor: MSc. Luong Tran Ngoc Khiet**

---

## Project Overview

This repository contains the C++ source code for the Swift-Load Logistics data structures and algorithms system. The project implements a suite of tools to sort cargo, manage truck loading sequences, optimise delivery routes, and maintain a high-speed warehouse inventory.

---

## Repository Structure

| File | Task | What It Covers |
|------|------|----------------|
| `task1_goods_sorting.cpp` | Task 1 | Goods ADT (P1), FIFO Queue (M1), Bubble Sort vs QuickSort (M2), Encapsulation (M3), OOP foundations (D2) |
| `task2_stack_routing.cpp` | Task 2 | LIFO Stack / function calls (P2, P3), Dijkstra's routing (D1), Big O analysis (P6), Efficiency measurement (P7), Trade-offs (M5) |
| `task3_avl_tree.cpp`      | Task 3 | AVL Tree implementation (P4, M4), Error handling & tests (P5), AVL vs Linear Search (D3), Implementation independence (D4) |

---

## How to Compile and Run

Requires: `g++` with C++11 support or later.

### Task 1 — Goods ADT, Queue & Sorting
```bash
g++ -std=c++11 -o task1 task1_goods_sorting.cpp
./task1
```

### Task 2 — Stack, Routing & Efficiency
```bash
g++ -std=c++11 -o task2 task2_stack_routing.cpp
./task2
```

### Task 3 — AVL Tree & Critical Evaluation
```bash
g++ -std=c++11 -o task3 task3_avl_tree.cpp
./task3
```

---

## Key Data Structures Implemented

### Goods ADT (Task 1)
- Private fields: `name`, `type`, `weight`
- Validated setter: `setWeight()` rejects non-positive values
- Demonstrates encapsulation and information hiding

### FIFO Queue (Task 1)
- Manages truck arrival sequence at loading bay
- `enqueue()` and `dequeue()` both O(1)
- Prevents truck starvation via FIFO ordering

### LIFO Stack (Task 2)
- Simulates CPU call stack for function call management
- Full formal specification with pre/post conditions
- Handles overflow and underflow gracefully

### AVL Tree (Task 3)
- Self-balancing BST keyed on cargo weight
- Handles all 4 rotation cases: LL, RR, LR, RL
- Guarantees O(log n) insert and search
- Null-safe and weight-validated insert

---

## Algorithm Complexity Summary

| Algorithm | Time (Average) | Space |
|-----------|---------------|-------|
| Bubble Sort | O(n²) | O(1) |
| QuickSort | O(n log n) | O(log n) |
| Dijkstra's | O((V+E) log V) | O(V) |
| AVL Insert | O(log n) | O(n) |
| AVL Search | O(log n) | O(1) |
| Linear Search | O(n) | O(1) |

---

## Test Results (Task 3 — P5)

All 16 test cases passed. Key tests include:
- ✅ Normal AVL insertions with automatic rebalancing
- ✅ Null pointer insert — error message, no crash
- ✅ Negative weight insert — rejected with clear message
- ✅ Search for existing item — correct item returned
- ✅ Search for non-existent item — graceful not-found message
- ✅ Stack underflow — error message, no memory corruption
- ✅ Sorting correctness — both algorithms produce identical output

---

*Submitted as part of Unit 19: Data Structures & Algorithms — Spring 2026*
