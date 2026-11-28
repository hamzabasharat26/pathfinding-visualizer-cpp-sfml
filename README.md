# Pathfinding Visualizer (C++17 and SFML)

Interactive city route planner that compares **Dijkstra**, **A\*** and **breadth-first search** on a road graph of 14 locations modelled on Islamabad landmarks. The graph, binary min-heap and queue are implemented from scratch.

## Highlights

- Step-by-step animation of node exploration
- Side-by-side comparison of path cost, hop count and nodes explored
- Traffic simulation that raises the weight of random roads
- Clear separation of data structures, algorithms and rendering

## Build

Requires CMake 3.16 or later, a C++17 compiler and SFML 2.6.

```bash
# Windows (vcpkg)
vcpkg install sfml:x64-windows
# Debian/Ubuntu (check the packaged SFML version is 2.6)
sudo apt install libsfml-dev
# macOS (check the installed major version)
brew install sfml@2

cmake -B build && cmake --build build
./build/CityTrafficNav
```

Run from the project root. Copy a TrueType font you are licensed to use to `assets/font.ttf`; no font is included.

## Controls

| Key | Action |
|---|---|
| Click | Choose source, then destination |
| Space | Run all three algorithms and compare |
| D / A / B | Switch to Dijkstra, A*, BFS |
| V | Toggle exploration animation |
| T | Spike traffic on three random roads (2x to 4x) |
| C | Restore base weights |
| R | Reset |

## Structure

```
src/
  main.cpp              window and event loop
  CityData.h            map data
  Graph.*               adjacency-list graph
  MinHeap.*, Queue.*    custom containers
  Algorithms.*          Dijkstra, A*, BFS
  Renderer.*            SFML drawing and sidebar
```

Design details are in [PROJECT_REPORT.md](PROJECT_REPORT.md). Built as a Data Structures and Algorithms course project.
