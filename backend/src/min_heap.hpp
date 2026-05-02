#pragma once
#include <queue>
#include <vector>
#include <functional>

// Generic min-heap wrapper around std::priority_queue.
// T must support operator< (or provide a custom Compare).
template<typename T, typename Compare = std::greater<T>>
class MinHeap {
public:
    MinHeap() = default;

    explicit MinHeap(std::vector<T> items) {
        for (auto& item : items)
            pq_.push(std::move(item));
    }

    void push(T item)       { pq_.push(std::move(item)); }
    T    pop()              { T t = pq_.top(); pq_.pop(); return t; }
    const T& top() const    { return pq_.top(); }
    bool empty()     const  { return pq_.empty(); }
    std::size_t size() const { return pq_.size(); }

private:
    std::priority_queue<T, std::vector<T>, Compare> pq_;
};
