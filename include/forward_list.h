#pragma once
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

template <typename T>
class ForwardList {
private:
    struct Node {
        T data = T();
        Node* next = nullptr;

        Node(const T& val, Node* nxt = nullptr) : data(val), next(nxt) {}
    };

    Node* first = nullptr;

public:
    class iterator {
        friend class ForwardList<T>;
        friend class const_iterator;
    private:
        Node* cur = nullptr;
    public:
        explicit iterator(Node* ptr = nullptr) : cur(ptr) {}

        T& operator*() const { return cur->data; }
        T* operator->() const { return &(cur->data); }

        iterator& operator++() {
            if (cur) cur = cur->next;
            return *this;
        }

        iterator operator++(int) {
            iterator copy(*this);
            if (cur) cur = cur->next;
            return copy;
        }

        friend bool operator==(const iterator& lhs, const iterator& rhs) {
            return lhs.cur == rhs.cur;
        }

        friend bool operator!=(const iterator& lhs, const iterator& rhs) {
            return lhs.cur != rhs.cur;
        }
    };

    class const_iterator {
        friend class ForwardList<T>;
    private:
        const Node* cur = nullptr;
    public:
        explicit const_iterator(const Node* ptr = nullptr) : cur(ptr) {}
        const_iterator(const iterator& it) : cur(it.cur) {}

        const T& operator*() const { return cur->data; }
        const T* operator->() const { return &(cur->data); }

        const_iterator& operator++() {
            if (cur) cur = cur->next;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator copy(*this);
            if (cur) cur = cur->next;
            return copy;
        }

        friend bool operator==(const const_iterator& lhs, const const_iterator& rhs) {
            return lhs.cur == rhs.cur;
        }

        friend bool operator!=(const const_iterator& lhs, const const_iterator& rhs) {
            return lhs.cur != rhs.cur;
        }
    };

    iterator begin() { return iterator(first); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(first); }
    const_iterator end() const { return const_iterator(nullptr); }
    const_iterator cbegin() const { return const_iterator(first); }
    const_iterator cend() const { return const_iterator(nullptr); }

    ForwardList() = default;

    explicit ForwardList(size_t n, const T& value = T()) {
        if (n == 0) return;
        first = new Node(value, nullptr);
        Node* cur = first;
        for (size_t i = 1; i < n; ++i) {
            cur->next = new Node(value, nullptr);
            cur = cur->next;
        }
    }

    // ForwardList<int> list = {1, 2, 3};
    ForwardList(std::initializer_list<T> init) {
        Node* tail = nullptr;
        for (const T& val : init) {
            Node* newNode = new Node(val, nullptr);
            if (!first) {
                first = newNode;
                tail = first;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
        }
    }

    ForwardList(const ForwardList& other) {
        if (!other.first) return;
        first = new Node(other.first->data, nullptr);
        Node* dst = first;
        Node* src = other.first->next;
        while (src) {
            dst->next = new Node(src->data, nullptr);
            dst = dst->next;
            src = src->next;
        }
    }

    ForwardList(ForwardList&& other) noexcept : first(other.first) {
        other.first = nullptr;
    }

    ForwardList& operator=(const ForwardList& other) {
        if (this == &other) return *this;
        ForwardList tmp(other);
        std::swap(first, tmp.first);
        return *this;
    }

    ForwardList& operator=(ForwardList&& other) noexcept {
        if (this == &other) return *this;
        clear();
        first = other.first;
        other.first = nullptr;
        return *this;
    }

    ~ForwardList() {
        clear();
    }

    bool empty() const {
        return first == nullptr;
    }

    T& front() {
        if (empty()) throw std::out_of_range("ForwardList is empty");
        return first->data;
    }

    const T& front() const {
        if (empty()) throw std::out_of_range("ForwardList is empty");
        return first->data;
    }

    void push_front(const T& value) {
        first = new Node(value, first);
    }

    void pop_front() {
        if (empty()) throw std::out_of_range("ForwardList is empty");
        Node* tmp = first;
        first = first->next;
        delete tmp;
    }

    iterator insert_after(iterator pos, const T& value) {
        if (pos.cur == nullptr) {
            throw std::out_of_range("Invalid iterator for insert_after");
        }
        Node* newNode = new Node(value, pos.cur->next);
        pos.cur->next = newNode;
        return iterator(newNode);
    }

    iterator erase_after(iterator pos) {
        if (pos.cur == nullptr || pos.cur->next == nullptr) {
            throw std::out_of_range("Invalid iterator for erase_after");
        }
        Node* toDelete = pos.cur->next;
        pos.cur->next = toDelete->next;
        delete toDelete;
        return iterator(pos.cur->next);
    }

    iterator find(const T& value) {
        Node* cur = first;
        while (cur) {
            if (cur->data == value) return iterator(cur);
            cur = cur->next;
        }
        return end();
    }

    const_iterator find(const T& value) const {
        const Node* cur = first;
        while (cur) {
            if (cur->data == value) return const_iterator(cur);
            cur = cur->next;
        }
        return end();
    }

    void clear() {
        Node* cur = first;
        while (cur) {
            Node* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
        first = nullptr;
    }

    bool operator==(const ForwardList& other) const {
        Node* a = first;
        Node* b = other.first;
        while (a && b) {
            if (a->data != b->data) return false;
            a = a->next;
            b = b->next;
        }
        return a == nullptr && b == nullptr;
    }

    bool operator!=(const ForwardList& other) const {
        return !(*this == other);
    }

    void reverse() {
        Node* prev = nullptr;
        Node* cur = first;
        while (cur != nullptr) {
            Node* nextNode = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nextNode;
        }
        first = prev;
    }

    // Задача №10: вывод элементов списка в обратном порядке за O(n) времени и O(1) памяти
    void printReverse(std::ostream& out = std::cout, const std::string& sep = " ") {
        if (empty()) return;

        reverse();

        Node* cur = first;
        while (cur != nullptr) {
            out << cur->data;
            if (cur->next != nullptr) {
                out << sep;
            }
            cur = cur->next;
        }

        reverse();
    }
};