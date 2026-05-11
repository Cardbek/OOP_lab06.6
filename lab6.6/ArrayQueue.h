#pragma once
#include <iostream>
#include <stdexcept>

template <typename T> class ArrayQueue;
template <typename T> std::istream& operator>>(std::istream& is, ArrayQueue<T>& q);

// (Завдання 10): Шаблон черги у вигляді гнучкого масиву (динамічного)
template <typename T>
class ArrayQueue {
private:
    T* data;
    size_t capacity_;
    size_t count_;
    size_t head_;
    size_t tail_;

    void resize(size_t new_cap) { // Гнучкий масив зростаючої довжини
        T* new_data = new T[new_cap];
        for (size_t i = 0; i < count_; ++i) {
            new_data[i] = data[(head_ + i) % capacity_];
        }
        delete[] data;
        data = new_data;
        head_ = 0;
        tail_ = count_;
        capacity_ = new_cap;
    }

public:
    ArrayQueue(size_t cap = 10) : capacity_(cap), count_(0), head_(0), tail_(0) {
        data = new T[capacity_];
    }

    ~ArrayQueue() { delete[] data; }

    // (Завдання 10): Добавлення – в кінці масиву
    void push_back(const T& val) {
        if (count_ == capacity_) resize(capacity_ * 2);
        data[tail_] = val;
        tail_ = (tail_ + 1) % capacity_;
        count_++;
    }

    // (Завдання 10): Видалення – на початку
    T pop_front() {
        if (count_ == 0) throw std::out_of_range("Черга порожня!");
        T val = data[head_];
        head_ = (head_ + 1) % capacity_;
        count_--;
        return val;
    }

    size_t size() const { return count_; }
    bool empty() const { return count_ == 0; }

    // Ітератор як набір методів класу (вкладений клас)
    class iterator {
        ArrayQueue* q;
        size_t index;
    public:
        iterator(ArrayQueue* queue, size_t idx) : q(queue), index(idx) {}
        bool operator!=(const iterator& other) const { return index != other.index; }
        iterator& operator++() { index++; return *this; }
        T& operator*() { return q->data[(q->head_ + index) % q->capacity_]; }
    };

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, count_); }

    // Дружній вивід як «нешаблонна» функція всередині класу
    friend std::ostream& operator<<(std::ostream& os, const ArrayQueue& q) {
        for (size_t i = 0; i < q.count_; ++i) {
            os << q.data[(q.head_ + i) % q.capacity_] << " ";
        }
        return os;
    }

    // Дружній ввід як зовнішня функція-шаблон (оголошення)
    friend std::istream& operator>> <>(std::istream& is, ArrayQueue<T>& q);
};

// Реалізація зовнішньої функції-шаблону для вводу
template <typename T>
std::istream& operator>>(std::istream& is, ArrayQueue<T>& q) {
    T val;
    is >> val;
    q.push_back(val);
    return is;
}