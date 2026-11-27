# Course Project Report: City Traffic Navigation System

**Course:** Data Structures & Algorithms (DSA)  
**Project Category:** Semester Course Project (CEP)  
**Implementation Language:** C++17  
**GUI Framework:** SFML (Simple and Fast Multimedia Library) 2.6.x  
**Build System:** CMake 3.15+  

---

## 1. Project Overview & Objectives

The **City Traffic Navigation System** is an interactive desktop application designed to model urban traffic routing and simulate pathfinding algorithms in real-time. It visualizes how different pathfinding strategies navigate a road network under dynamically changing traffic conditions.

### Core Objectives:
1. **Custom Data Structures:** Implement fundamental data structures (Priority Queue/Min-Heap, Queue, Graph) completely from scratch without using STL containers for their underlying operations.
2. **Algorithm Implementation:** Implement and compare three core pathfinding algorithms:
   * **Dijkstra's Algorithm** (optimal weighted pathfinding)
   * **A\* Search** (heuristically-guided weighted pathfinding)
   * **Breadth-First Search (BFS)** (optimal hop-count/unweighted pathfinding)
3. **Real-Time Visualization:** Design an interactive GUI using SFML that displays a city graph, visualizes search space exploration step-by-step, allows point-and-click source/destination selection, and simulates traffic spikes.
4. **Performance Profiling:** Provide an analytics sidebar that compares algorithm metrics in real-time, including:
   * Total Path Cost (travel time in minutes)
   * Hop Count
   * Nodes Explored (frontier size)
   * Priority Queue Operations (inserts/extracts)
   * Edge Relaxations

---

## 2. Project Directory Structure

The repository is structured as a professional CMake project:

```text
├── assets/
│   └── font.ttf               # TTF Font for rendering UI text labels
├── src/
│   ├── main.cpp               # App entrypoint and window event loop
│   ├── AppState.h             # Shared structures (PathResult, AlgoStep, Enums)
│   ├── CityData.h             # Hardcoded city map data (14 nodes, 22 edges)
│   ├── Graph.h / Graph.cpp    # Custom Graph (adjacency list)
│   ├── MinHeap.h / MinHeap.cpp# Custom Priority Queue (Binary Min-Heap)
│   ├── Queue.h / Queue.cpp    # Custom FIFO Queue (Singly-Linked List)
│   ├── Algorithms.h / .cpp    # Pathfinding algorithm implementations
│   └── Renderer.h / .cpp      # SFML shapes, sidebar panel, text rendering
├── CMakeLists.txt             # Project CMake configuration
└── README.md                  # Quick-start installation instructions
```

---

## 3. Custom Data Structures (From Scratch)

To satisfy academic requirements, all key data structures are implemented from scratch, avoiding STL data structure shortcuts.

### 3.1. Binary Min-Heap (`MinHeap`)
Used as the priority queue for Dijkstra's and A* search. It guarantees that the node with the lowest current cost or $f$-score is always expanded next.

* **Memory Representation:** Contiguous memory via `std::vector<HeapNode>`.
* **Formula Mapping (0-indexed array):**
  * $\text{Parent}(i) = \lfloor(i - 1) / 2\rfloor$
  * $\text{Left Child}(i) = 2i + 1$
  * $\text{Right Child}(i) = 2i + 2$
* **Complexity:**
  * Insertion ($O(\log V)$ via `bubbleUp`)
  * Extract Minimum ($O(\log V)$ via `sinkDown`)
* **Memory Management:** Lazy deletion is utilized. Instead of updating elements inside the heap (which requires tracking item-to-index maps), stale duplicate entries remain in the heap and are skipped by the algorithm using a tracking `settled` array.

---

### 3.2. FIFO Queue (`Queue`)
Used by the Breadth-First Search (BFS) algorithm to track the frontier level-by-level.

* **Design:** Singly-Linked List with `head_` and `tail_` pointers.
* **Complexity:**
  * Enqueue: $O(1)$ (inserting at `tail_`)
  * Dequeue: $O(1)$ (removing from `head_`)
* **Destructor Safeguard:** Explicitly traverses and deletes all dynamic nodes upon destruction or clear operations to prevent memory leaks during multiple runs.

---

### 3.3. Adjacency List Graph (`Graph`)
Represents the city road network.

* **Representation:** Adjacency List built using `std::unordered_map<int, std::vector<AdjEntry>>`.
* **Dynamic Weight Adjustment:** Designed to support real-time weight changes for traffic simulation. The `updateEdgeWeight` method traverses the adjacency lists of both endpoints and updates their weights in $O(\text{degree})$ time.

---

## 4. Pathfinding Algorithms & Comparison

### 4.1. Dijkstra's Algorithm
Finds the absolute shortest path on a weighted graph.

* **Method:** Starting at the source, it iteratively relaxes neighbor edges and pushes updated costs to the `MinHeap`. Nodes are settled once they are extracted from the heap.
* **Complexity:** $\mathcal{O}((V + E) \log V)$ time, $\mathcal{O}(V)$ auxiliary space.

### 4.2. A\* Search Algorithm
Improves search efficiency by guiding the search towards the destination using a heuristic function.

* **Mathematical Formula:** $f(n) = g(n) + h(n)$
  * $g(n)$: Actual path cost from the source to node $n$.
  * $h(n)$: Estimated cost from node $n$ to the destination.
* **Heuristic Choice:** Euclidean Distance:
  $$h(n) = \frac{\sqrt{(x_n - x_{\text{dest}})^2 + (y_n - y_{\text{dest}})^2}}{\text{SPEED\_SCALE}}$$
* **Admissibility & Optimality:** $\text{SPEED\_SCALE}$ is set to `50.0f` to translate pixel coordinates into travel minutes without overestimating the actual shortest travel time. Since $h(n) \le h^*(n)$ (actual minimum cost), A\* is guaranteed to find the optimal path while exploring significantly fewer nodes than Dijkstra.

### 4.3. Breadth-First Search (BFS)
Explores the graph layer-by-layer.

* **Method:** Ignores edge weights (considers all weights equal to 1 hop) and computes paths with the minimum number of intersections/edges (hops).
* **Complexity:** $\mathcal{O}(V + E)$ time, $\mathcal{O}(V)$ space.
* **Trade-off:** In a road network where edge weights (traffic/lengths) vary, BFS paths will contain fewer turns/hops but may take much longer in total travel time.

---

## 5. UI Architecture & Interactive Features

The user interface is built on a virtual viewport of $1200 \times 620$ pixels, mapped to the native screen resolution using `sf::View` to support automatic fullscreen scaling.

```text
┌───────────────────────────────────────────┬────────────────────────┐
│                                           │                        │
│             CANVAS (900 x 620)            │    SIDEBAR (300 px)    │
│  [Node 0] ─────────── [Node 1]            │                        │
│     │                     │               │   ALGORITHM METRICS    │
│     │   (Draws Roads,     │               │   Dijkstra vs A* vs BFS│
│     │    Traffic levels,  │               │                        │
│  [Node 5] ─────────── [Node 6]            │   CONTROLS LEGEND      │
│                                           │                        │
└───────────────────────────────────────────┴────────────────────────┘
```

### 5.1. Rendering Pipelines
* **Edges:** Rendered as thick rotated rectangles (`sf::RectangleShape`) with colors representing traffic intensity (Gray = Normal, Red = High Traffic, Amber = Part of Selected Shortest Path).
* **Nodes:** Rendered as circular shapes with outer glowing rings for selected endpoints. Text labels showing node IDs and name overlays are computed and rendered dynamically using standard font assets.
* **Sidebar Panel:** A darker vertical segment displaying real-time comparisons, algorithm states, step-by-step visualizer progress, and keybind instructions.

### 5.2. Interaction Features
* **Point-and-Click Selection:** Translates physical cursor clicks into virtual coordinates using `window.mapPixelToCoords()`. A hit-test checks if the click lies within the node radius.
* **Visual Exploration Animation:** Pressing `V` runs the selected algorithm step-by-step. Visited nodes are colored purple (`COL_VISITED`), nodes currently inside the queue are colored cyan (`COL_IN_QUEUE`), and the settled path is marked in amber.
* **Traffic Simulation:** Pressing `T` randomly selects 3 edges and increases their base travel weight by a random multiplier ($2\times \text{ to } 4\times$). Pressing `C` clears all traffic spikes and restores base weights.

---

## 6. How to Build and Run the Project

### Prerequisites:
1. A C++17 compatible compiler (GCC, Clang, or MSVC).
2. CMake (version 3.15 or higher).
3. **SFML 2.6.x** development libraries installed.
4. A TrueType font saved at `assets/font.ttf`.

### Compilation Steps (Terminal):

1. **Configure the build files:**
   ```bash
   cmake -B build
   ```
2. **Compile the executable:**
   ```bash
   cmake --build build --config Release
   ```
3. **Execute the application:**
   * **Windows:**
     ```bash
     .\build\Release\CityTrafficNav.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./build/CityTrafficNav
     ```

---

## 7. Controls Summary Cheat Sheet

| Key / Mouse | Action |
|---|---|
| **Left Click** | Select source node, then select destination node |
| **Spacebar** | Run all 3 algorithms and populate the comparison metrics table |
| **D** | Switch active visualization algorithm to **Dijkstra's** |
| **A** | Switch active visualization algorithm to **A\* Search** |
| **B** | Switch active visualization algorithm to **BFS** |
| **V** | Toggle visual step-by-step path exploration animation |
| **T** | Inject Traffic: Spikes 3 random roads (increases weights by $2\times$ to $4\times$) |
| **C** | Clear Traffic: Resets all roads to their original base weights |
| **R** | Reset: Clears current source/destination, computed paths, and traffic |
