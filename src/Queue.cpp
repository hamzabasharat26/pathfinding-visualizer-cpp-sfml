// Queue.cpp
#include "Queue.h"

// Destructor: free all remaining nodes to prevent memory leaks
Queue::~Queue() { clear(); }

// Enqueue: append to tail — O(1)
void Queue::enqueue(int value) {
    Node* n = new Node{value, nullptr};
    if (tail_) tail_->next = n;
    else       head_ = n;
    tail_ = n;
    ++size_;
}

// Dequeue: remove from head — O(1)
int Queue::dequeue() {
    if (!head_) throw std::runtime_error("Queue is empty");
    int val  = head_->val;
    Node* old = head_;
    head_ = head_->next;
    if (!head_) tail_ = nullptr;
    delete old;
    --size_;
    return val;
}

bool Queue::isEmpty() const { return size_ == 0; }
int  Queue::size()    const { return size_; }

// Free every remaining node — O(n)
void Queue::clear() {
    while (!isEmpty()) dequeue();
}
