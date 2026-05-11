#pragma once
#include <iostream>
#include "ArrayQueue.h"
#include "ListDeque.h"

//  Шаблон стеку з параметром-шаблоном
template <typename T, template <typename> class Container> class Stack;
template <typename T, template <typename> class Container>
std::istream& operator>>(std::istream& is, Stack<T, Container>& s);

template <typename T, template <typename> class Container>
class Stack {
private:
    Container<T> c;
public:
    void push(const T& val) { c.push_back(val); }
    T pop() { return c.pop_back(); }
    size_t size() const { return c.size(); }
    bool empty() const { return c.empty(); }

    //  Ввід/вивід (Спосіб 1 та 2)
    friend std::ostream& operator<<(std::ostream& os, const Stack& s) {
        os << s.c;
        return os;
    }
    friend std::istream& operator>> <>(std::istream& is, Stack<T, Container>& s);
};

// Спеціалізація стеку для використання Черги (Завдання 10)
// Адаптуєм FIFO (чергу) під LIFO (стек)
template <typename T>
class Stack<T, ArrayQueue> {
private:
    ArrayQueue<T> c;
public:
    void push(const T& val) {
        c.push_back(val);
        size_t s = c.size();
        for (size_t i = 0; i < s - 1; ++i) {
            c.push_back(c.pop_front()); // Прокручуємо чергу
        }
    }

    T pop() { return c.pop_front(); }
    size_t size() const { return c.size(); }
    bool empty() const { return c.empty(); }

    friend std::ostream& operator<<(std::ostream& os, const Stack& s) { os << s.c; return os; }
    template <typename U, template <typename> class C>
    friend std::istream& operator>>(std::istream& is, Stack<U, C>& st);
};

template <typename T, template <typename> class Container>
std::istream& operator>>(std::istream& is, Stack<T, Container>& s) {
    T val;
    is >> val;
    s.push(val);
    return is;
}