// Algorithms.cpp
#include "Algorithms.h"
#include "MinHeap.h"
#include "Queue.h"
#include <limits>
#include <cmath>
#include <algorithm>

static constexpr float INF = std::numeric_limits<float>::infinity();

// SPEED_SCALE: pixels per minute used in A* heuristic.
// Set to 50.0f to guarantee admissibility across all 22 edges in this graph.
// (max pixel_dist / 50.0f ≈ 4.9 min; min edge weight = 5 min — safe margin)
static constexpr float SPEED_SCALE = 50.0f;

// ── Dijkstra ──────────────────────────────────────────────────────────────
// Greedy shortest-path via MinHeap. Explores all reachable nodes by increasing
// distance. Lazy deletion: heap may hold stale entries; settled[] skips them.
PathResult Algorithms::dijkstra(const Graph& graph, int src, int dst, int N) {
    PathResult res;
    res.found = false;
    res.nodesExplored = res.pqOperations = res.relaxations = 0;

    std::vector<float> dist(N, INF);
    std::vector<int>   parent(N, -1);
    std::vector<bool>  settled(N, false);

    MinHeap pq;
    dist[src] = 0.0f;
    pq.insert(0.0f, src);
    res.pqOperations++;
    res.steps.push_back({ AlgoStep::Type::Visit, src, -1, 0.0f });

    while (!pq.isEmpty()) {
        HeapNode top = pq.extractMin();
        res.pqOperations++;
        int   u     = top.nodeId;
        float uDist = top.priority;

        if (settled[u]) continue;  // stale entry — skip (lazy deletion)
        settled[u] = true;
        res.nodesExplored++;
        res.steps.push_back({ AlgoStep::Type::Settle, u, parent[u], uDist });

        if (u == dst) { res.found = true; break; }

        for (const auto& adj : graph.neighbors(u)) {
            int   v       = adj.to;
            float newDist = uDist + adj.weight;
            if (newDist < dist[v]) {
                dist[v]   = newDist;
                parent[v] = u;
                pq.insert(newDist, v);
                res.pqOperations++;
                res.relaxations++;
                res.steps.push_back({ AlgoStep::Type::Relax, v, u, newDist });
            }
        }
    }

    if (res.found) {
        res.path      = reconstructPath(parent, src, dst);
        res.totalCost = dist[dst];
        res.hopsCount = static_cast<int>(res.path.size()) - 1;
    }
    return res;
}

// ── A* heuristic ─────────────────────────────────────────────────────────
// Euclidean distance scaled by SPEED_SCALE.
// Admissible: h(n) ≤ true cost to goal for all nodes with SPEED_SCALE = 50.0f.
float Algorithms::heuristic(const CityNode& a, const CityNode& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy) / SPEED_SCALE;
}

// ── A* ───────────────────────────────────────────────────────────────────
// Guided search: f(n) = g(n) + h(n). Expands nodes in order of estimated
// total cost. With admissible h, always finds optimal path — and explores
// fewer nodes than Dijkstra (visible in the DSA stats panel).
PathResult Algorithms::aStar(const Graph& graph, int src, int dst,
                              const std::vector<CityNode>& nodes) {
    int N = static_cast<int>(nodes.size());
    PathResult res;
    res.found = false;
    res.nodesExplored = res.pqOperations = res.relaxations = 0;

    std::vector<float> gScore(N, INF);
    std::vector<int>   parent(N, -1);
    std::vector<bool>  closed(N, false);

    MinHeap pq;
    gScore[src] = 0.0f;
    float fSrc  = heuristic(nodes[src], nodes[dst]);
    pq.insert(fSrc, src);
    res.pqOperations++;
    res.steps.push_back({ AlgoStep::Type::Visit, src, -1, fSrc });

    while (!pq.isEmpty()) {
        HeapNode top = pq.extractMin();
        res.pqOperations++;
        int u = top.nodeId;

        if (closed[u]) continue;
        closed[u] = true;
        res.nodesExplored++;
        res.steps.push_back({ AlgoStep::Type::Settle, u, parent[u], gScore[u] });

        if (u == dst) { res.found = true; break; }

        for (const auto& adj : graph.neighbors(u)) {
            int   v      = adj.to;
            float tentG  = gScore[u] + adj.weight;
            if (tentG < gScore[v]) {
                gScore[v] = tentG;
                parent[v] = u;
                float fV  = tentG + heuristic(nodes[v], nodes[dst]);
                pq.insert(fV, v);
                res.pqOperations++;
                res.relaxations++;
                res.steps.push_back({ AlgoStep::Type::Relax, v, u, tentG });
            }
        }
    }

    if (res.found) {
        res.path      = reconstructPath(parent, src, dst);
        res.totalCost = gScore[dst];
        res.hopsCount = static_cast<int>(res.path.size()) - 1;
    }
    return res;
}

// ── BFS ──────────────────────────────────────────────────────────────────
// Level-order traversal using scratch linked-list Queue.
// Finds minimum hop-count path; does NOT minimise edge weights.
// After path found, sum actual edge weights for display.
PathResult Algorithms::bfs(const Graph& graph, int src, int dst, int N) {
    PathResult res;
    res.found = false;
    res.nodesExplored = res.pqOperations = res.totalCost = 0;

    std::vector<bool> visited(N, false);
    std::vector<int>  parent(N, -1);

    Queue q;
    visited[src] = true;
    q.enqueue(src);
    res.steps.push_back({ AlgoStep::Type::Visit, src, -1, 0.0f });

    while (!q.isEmpty()) {
        int u = q.dequeue();
        res.nodesExplored++;
        res.steps.push_back({ AlgoStep::Type::Settle, u, parent[u], 0.0f });

        if (u == dst) { res.found = true; break; }

        for (const auto& adj : graph.neighbors(u)) {
            int v = adj.to;
            if (!visited[v]) {
                visited[v] = true;
                parent[v]  = u;
                q.enqueue(v);
                res.steps.push_back({ AlgoStep::Type::Relax, v, u, 0.0f });
            }
        }
    }

    if (res.found) {
        res.path      = reconstructPath(parent, src, dst);
        res.hopsCount = static_cast<int>(res.path.size()) - 1;
        // Compute actual weighted cost along the BFS path (for display only)
        for (int i = 0; i + 1 < static_cast<int>(res.path.size()); ++i) {
            int a = res.path[i], b = res.path[i + 1];
            for (const auto& adj : graph.neighbors(a)) {
                if (adj.to == b) { res.totalCost += adj.weight; break; }
            }
        }
    }
    return res;
}

// ── Path reconstruction ───────────────────────────────────────────────────
// Trace parent[] from dst back to src, then reverse — O(V)
std::vector<int> Algorithms::reconstructPath(
    const std::vector<int>& parent, int src, int dst)
{
    std::vector<int> path;
    for (int cur = dst; cur != -1; cur = parent[cur])
        path.push_back(cur);
    std::reverse(path.begin(), path.end());
    if (path.empty() || path[0] != src) return {};
    return path;
}
