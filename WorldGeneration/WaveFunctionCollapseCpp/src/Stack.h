#pragma once

#include <stdexcept>
#include <vector>

// Simple stack, mirrors ClassStack.py
template <typename T>
class Stack {
public:
    bool is_empty() const { return items.empty(); }

    void push(const T& item) { items.push_back(item); }

    T pop() {
        if (is_empty()) {
            throw std::out_of_range("pop from empty stack");
        }
        T item = items.back();
        items.pop_back();
        return item;
    }

    int size() const { return static_cast<int>(items.size()); }

private:
    std::vector<T> items;
};