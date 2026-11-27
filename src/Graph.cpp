// Graph.cpp
#include "Graph.h"

Graph::Graph(int nodeCount) : nodeCount_(nodeCount) {}

void Graph::build(const std::vector<CityEdge>& edges) {
    adjList_.clear();
    for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
        const auto& e = edges[i];
        adjList_[e.from].push_back({ e.to,   e.currentWeight, i });
        adjList_[e.to  ].push_back({ e.from, e.currentWeight, i });
    }
}

const std::vector<AdjEntry>& Graph::neighbors(int nodeId) const {
    static const std::vector<AdjEntry> empty;
    auto it = adjList_.find(nodeId);
    return (it != adjList_.end()) ? it->second : empty;
}

void Graph::updateEdgeWeight(int from, int to, float newWeight,
                              std::vector<CityEdge>& edges) {
    auto update = [&](int a, int b) {
        for (auto& entry : adjList_[a]) {
            if (entry.to == b) {
                entry.weight = newWeight;
                edges[entry.edgeIndex].currentWeight = newWeight;
            }
        }
    };
    update(from, to);
    update(to, from);
}

int Graph::nodeCount() const { return nodeCount_; }
