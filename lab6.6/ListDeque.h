#pragma once
#include <iostream>
#include <stdexcept>

template <typename T> class ListDeque;
template <typename T> std::istream& operator>>(std::istream& is, ListDeque<T>& d);

//  (Завдання 19): Двостороння черга у вигляді двонаправленого списку
template <typename T>
class ListDeque {
private:
    struct Node {
        T val;
        Node* next;
        Node* prev;
        Node(T v) : val(v), next(nullptr), prev(nullptr) {}
    };
    Node* head_;
    Node* tail_;
    size_t count_;

public:
    ListDeque() : head_(nullptr), tail_(nullptr), count_(0) {}

    ~ListDeque() {
        while (!empty()) pop_front();
    }

    void push_back(const T& val) {
        Node* p = new Node(val);
        if (empty()) { head_ = tail_ = p; }
        else { tail_->next = p; p->prev = tail_; tail_ = p; }
        count_++;
    }
    void push_front(const T& val) {
        Node* p = new Node(val);
        if (empty()) { head_ = tail_ = p; }
        else { p->next = head_; head_->prev = p; head_ = p; }
        count_++;
    }

    T pop_back() { 
        if (empty()) throw std::out_of_range("Дека порожня!");
        T val = tail_->val;
        Node* p = tail_;
        tail_ = tail_->prev;
        if (tail_) tail_->next = nullptr;
        else head_ = nullptr;
        delete p;
        count_--;
        return val;
    }
    T pop_front() {
        if (empty()) throw std::out_of_range("Дека порожня!");
        T val = head_->val;
        Node* p = head_;
        head_ = head_->next;
        if (head_) head_->prev = nullptr;
        else tail_ = nullptr;
        delete p;
        count_--;
        return val;
    }

    size_t size() const { return count_; }
    bool empty() const { return count_ == 0; }

    // Ітератор як набір методів класу
    class iterator {
        Node* current;
    public:
        iterator(Node* node) : current(node) {}
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++() { if (current) current = current->next; return *this; }
        T& operator*() { return current->val; }
    };

    iterator begin() { return iterator(head_); }
    iterator end() { return iterator(nullptr); }

    // Вивід - нешаблонна всередині
    friend std::ostream& operator<<(std::ostream& os, const ListDeque& d) {
        Node* curr = d.head_;
        while (curr) { os << curr->val << " "; curr = curr->next; }
        return os;
    }

    // Ввід - зовнішня функція-шаблон
    friend std::istream& operator>> <>(std::istream& is, ListDeque<T>& d);
};

template <typename T>
std::istream& operator>>(std::istream& is, ListDeque<T>& d) {
    T val;
    is >> val;
    d.push_back(val);
    return is;
}