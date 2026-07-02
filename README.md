# Swift-Load Logistics — Data Structures & Algorithms

**Unit 19 | Final Assignment**

**Author:** Yin Myat Noe Oo

**Academic Year:** 2026-2027

**Institution:** Saigon Business School

---

## Project Overview

This project implements a comprehensive cargo management system for **Swift-Load Logistics**, a cargo delivery company managing warehouse inventory and delivery truck operations. The system addresses key challenges in cargo tracking, truck loading bay management, cargo sorting, delivery route optimization, and inventory retrieval using appropriate data structures and algorithms.

All implementations are written in **C++** and demonstrate the practical application of data structures and algorithms to solve real-world logistics problems.

---

## Features Implemented

### Task 1: System Architecture and Cargo Sorting

| Feature | Description |
|---------|-------------|
| **Goods Data Structure (P1)** | `struct Goods` with name, type, weight — initialization and weight update operations |
| **FIFO Queue (M1)** | Queue-based truck loading bay management (T-X01, T-Y02, T-Z03) |
| **Sorting Algorithms (M2)** | Bubble Sort (O(n²)) and QuickSort (O(n log n)) comparison with unique dataset |
| **Encapsulation (M3)** | `GoodsSecure` class with private fields and validated setters |
| **ADT & OOP (D2)** | Discussion on ADTs as the foundation for object-orientation |

### Task 2: Operational Optimization and Efficiency

| Feature | Description |
|---------|-------------|
| **Memory Stack (P2)** | Function call stack demonstration (`main()` → `loadTruck()` → `calculateWeight()`) |
| **Stack ADT (P3)** | Template-based LIFO stack with push, pop, top, isEmpty, size, clear |
| **Asymptotic Analysis (P6)** | Big O notation — Linear Search (O(n)) vs Binary Search (O(log n)) |
| **Efficiency Measurement (P7)** | Time (`<chrono>`) and Space (`sizeof`) measurement |
| **ADT Trade-offs (M5)** | Array vs Linked List comparison for logistics systems |
| **Shortest Path Algorithms (D1)** | Dijkstra and A* algorithms compared with visual illustrations |

### Task 3: Implementation and Technical Critique

| Feature | Description |
|---------|-------------|
| **AVL Tree (P4)** | Self-balancing BST with insert, delete, search, and rotations |
| **Error Handling (P5)** | 10 test cases with 100% pass rate — validation for empty name, negative weight, duplicates |
| **Performance Benchmark (M4)** | 10,000 items inserted in 9ms, 1,000 searches in 834 μs |
| **Critical Evaluation (D3)** | AVL Tree vs Linear Search — O(log n) vs O(n) |
| **Implementation-Independent DS (D4)** | Maintainability, Portability, Flexibility benefits |

---

## Technologies Used

- **C++17** — Core programming language
- **Standard Template Library (STL)** — `vector`, `queue`, `list`, `chrono`
- **AVL Tree** — Self-balancing binary search tree
- **Dijkstra & A*** — Shortest path algorithms
- **Git & GitHub** — Version control

---

## How to Run

### Prerequisites
- C++ Compiler (g++, Visual Studio, or any C++17-compatible compiler)

### Steps

1. **Clone the repository:**
   ```bash
   git clone https://github.com/yourusername/SwiftLoad-Logistics-DSA.git
   cd SwiftLoad-Logistics-DSA
