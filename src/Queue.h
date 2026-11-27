// Queue.h
#pragma once
#include <stdexcept>

/**
 * Queue — singly-linked-list FIFO queue.
 *
 * True O(1) enqueue and O(1) dequeue — no array shifting.
 * Used by BFS to explore nodes level by level (shortest hop-count first).
 *
 * Time:  enqueue O(1), dequeue O(1)
 * Space: O(V) where V = nodes currently in queue
 *
 * IMPORTANT: destructor frees all allocated nodes to prevent memory leaks.
 */
class Queue {
public:
    Queue() = default;
    ~Queue();                   // BUG FIX: must free linked-list nodes
    Queue(const Queue&)            = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(int value);
    int  dequeue();
    bool isEmpty() const;
    int  size()    const;
    void clear();

private:
    struct Node { int val; Node* next; };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int   size_ = 0;
};
