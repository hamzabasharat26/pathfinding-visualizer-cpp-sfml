// MinHeap.cpp
#include "MinHeap.h"
#include <algorithm>

// Insert: append then restore heap property upward — O(log n)
void MinHeap::insert(float priority, int nodeId) {
    heap_.push_back({priority, nodeId});
    bubbleUp(static_cast<int>(heap_.size()) - 1);
}

// ExtractMin: swap root with last, remove last, restore downward — O(log n)
HeapNode MinHeap::extractMin() {
    if (isEmpty()) throw std::runtime_error("MinHeap is empty");
    HeapNode top = heap_[0];
    heap_[0] = heap_.back();
    heap_.pop_back();
    if (!isEmpty()) sinkDown(0);
    return top;
}

bool MinHeap::isEmpty() const { return heap_.empty(); }
int  MinHeap::size()    const { return static_cast<int>(heap_.size()); }
void MinHeap::clear()         { heap_.clear(); }

// Move a node up until heap property restored — O(log n)
void MinHeap::bubbleUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap_[parent].priority <= heap_[i].priority) break;
        std::swap(heap_[parent], heap_[i]);
        i = parent;
    }
}

// Move a node down until heap property restored — O(log n)
void MinHeap::sinkDown(int i) {
    int n = static_cast<int>(heap_.size());
    while (true) {
        int smallest = i;
        int left  = 2 * i + 1;
        int right = 2 * i + 2;
        if (left  < n && heap_[left].priority  < heap_[smallest].priority) smallest = left;
        if (right < n && heap_[right].priority < heap_[smallest].priority) smallest = right;
        if (smallest == i) break;
        std::swap(heap_[i], heap_[smallest]);
        i = smallest;
    }
}
