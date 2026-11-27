# City Traffic Navigation System

This is a C++17 City Traffic Navigation System built using SFML 2.6 for the GUI. It implements Dijkstra's, A*, and BFS shortest path algorithms, with all underlying data structures (Graph, MinHeap, Queue) implemented completely from scratch.

## Keyboard Controls

| Key    | Action                                           |
|--------|--------------------------------------------------|
| Click  | Select source node, then destination node        |
| Space  | Run all 3 algorithms and show path + stats comparison |
| D      | Switch active algorithm to Dijkstra's           |
| A      | Switch active algorithm to A* Search             |
| B      | Switch active algorithm to BFS                   |
| V      | Toggle visual step-by-step exploration animation |
| T      | Inject traffic: spike 3 random edges (2x - 4x)   |
| C      | Clear traffic and restore base weights           |
| R      | Reset active selection, results, and traffic     |

## Prerequisites & Installation

### Windows
1. Install SFML 2.6 using vcpkg:
   ```bash
   vcpkg install sfml:x64-windows
   ```
2. Or download SFML 2.6.x directly from [sfml-dev.org](https://www.sfml-dev.org/) and link it in your build environment.

### Linux
```bash
sudo apt install libsfml-dev
```

### macOS
```bash
brew install sfml
```

## Build & Run

```bash
cmake -B build && cmake --build build
./build/CityTrafficNav
```
*Note: Ensure a TTF font is present at `assets/font.ttf` before running.*

## Font

The font file is not included. Copy any TrueType font you are licensed to use to `assets/font.ttf` before running.
