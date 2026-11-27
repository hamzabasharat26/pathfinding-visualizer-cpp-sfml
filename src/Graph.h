// Graph.h
#pragma once
#include <vector>
#include <unordered_map>
#include "CityData.h"

struct AdjEntry {
    int   to;
    float weight;
    int   edgeIndex;  // index into master edge list for state/weight updates
};

/**
 * Graph — weighted undirected graph, adjacency list representation.
 *
 * Adjacency list: unordered_map<int, vector<AdjEntry>>
 *   - Average O(1) node lookup
 *   - O(deg(v)) neighbor iteration
 *
 * Supports dynamic weight updates for real-time traffic simulation.
 *
 * Space: O(V + E)
 */
class Graph {
public:
    explicit Graph(int nodeCount);

    // Build adjacency list from edge list — O(E)
    void build(const std::vector<CityEdge>& edges);

    // Return neighbour list for a node — O(1) average
    const std::vector<AdjEntry>& neighbors(int nodeId) const;

    // Update weight in both directions (traffic simulation) — O(deg)
    void updateEdgeWeight(int from, int to, float newWeight,
                          std::vector<CityEdge>& edges);

    int nodeCount() const;

private:
    int nodeCount_;
    std::unordered_map<int, std::vector<AdjEntry>> adjList_;
};
