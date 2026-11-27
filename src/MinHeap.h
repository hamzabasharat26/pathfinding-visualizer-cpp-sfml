// MinHeap.h
#pragma once
#include <vector>
#include <stdexcept>

struct HeapNode {
    float priority;  // distance (Dijkstra) or f-score (A*)
    int   nodeId;
};

/**
 * MinHeap — binary min-heap implementing a priority queue.
 *
 * Internal array layout (1-indexed parent/child formulas, 0-based array):
 *   Parent of index i  → (i-1)/2
 *   Left child of i    → 2i+1
 *   Right child of i   → 2i+2
 *
 * Used by Dijkstra and A* to always expand the lowest-cost frontier node.
 * Lazy deletion is used: stale entries remain in the heap but are skipped
 * by the caller checking a `settled[]` array.
 *
 * Time:  insert O(log n), extractMin O(log n)
 * Space: O(V) where V = number of graph nodes
 */
class MinHeap {
public:
    void     insert(float priority, int nodeId);
    HeapNode extractMin();
    bool     isEmpty() const;
    int      size()    const;
    void     clear();

private:
    std::vector<HeapNode> heap_;
    void bubbleUp(int index);
    void sinkDown(int index);
};
