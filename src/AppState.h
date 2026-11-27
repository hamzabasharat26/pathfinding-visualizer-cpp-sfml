#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

// Controls the fill color rendered for each node
enum class NodeState {
    Default,      // idle / unvisited
    Source,       // selected start node
    Destination,  // selected end node
    InQueue,      // inside the priority queue / BFS queue
    Visited,      // settled / popped from queue
    OnPath        // part of the final shortest path
};

// Controls the draw style for each road segment
enum class EdgeState {
    Default,
    OnPath,
    HighTraffic   // set by traffic simulation (T key)
};

// One recorded step during algorithm execution — drives V-key animation
struct AlgoStep {
    enum class Type { Visit, Relax, Settle, PathFound };
    Type  type;
    int   nodeId;
    int   fromId;  // -1 if not applicable
    float cost;
};

// Returned by every algorithm function
struct PathResult {
    std::vector<int>      path;           // node IDs source → destination
    float                 totalCost   = 0;
    int                   hopsCount   = 0;
    int                   nodesExplored = 0;
    int                   pqOperations  = 0;
    int                   relaxations   = 0;
    std::vector<AlgoStep> steps;          // animation frame sequence
    bool                  found = false;
};

// Which algorithm is active
enum class AlgoType { Dijkstra, AStar, BFS };
