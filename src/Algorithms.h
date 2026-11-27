// Algorithms.h
#pragma once
#include "Graph.h"
#include "AppState.h"
#include "CityData.h"
#include <vector>

class Algorithms {
public:
    /**
     * Dijkstra's shortest path.
     * Uses MinHeap (scratch implementation) as priority queue.
     * Lazy-deletion: stale heap entries skipped via settled[] array.
     * Time: O((V+E) log V)   Space: O(V)
     */
    static PathResult dijkstra(const Graph& graph,
                               int source, int destination,
                               int nodeCount);

    /**
     * A* search — Euclidean heuristic h(n) = dist(n, goal) / SPEED_SCALE.
     * SPEED_SCALE = 50.0f ensures admissibility: h(n) never overestimates.
     * f(n) = g(n) + h(n); guaranteed optimal when heuristic is admissible.
     * Explores fewer nodes than Dijkstra — heuristic advantage visible in stats.
     * Time: O((V+E) log V) guided   Space: O(V)
     */
    static PathResult aStar(const Graph& graph,
                            int source, int destination,
                            const std::vector<CityNode>& nodes);

    /**
     * Breadth-First Search — finds fewest hops (unweighted shortest path).
     * Uses Queue (scratch linked-list implementation).
     * Does NOT guarantee minimum travel time — useful for hop-count comparison.
     * Time: O(V+E)   Space: O(V)
     */
    static PathResult bfs(const Graph& graph,
                          int source, int destination,
                          int nodeCount);

private:
    // Reconstruct path from parent array by tracing dst → src then reversing
    static std::vector<int> reconstructPath(
        const std::vector<int>& parent, int source, int destination);

    // Admissible Euclidean heuristic for A* — SPEED_SCALE tuned for this graph
    static float heuristic(const CityNode& a, const CityNode& b);
};
