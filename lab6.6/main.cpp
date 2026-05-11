#include <iostream>
#include <Windows.h>
#include "Stack.h"

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    //  1: Стек цілих чисел (int) на базі масиву-черги (ArrayQueue)
    cout << "=== 1. Stack<int, ArrayQueue> ===" << endl;
    Stack<int, ArrayQueue> stack_on_queue;

    cout << "Введіть 3 числа: ";
    for (int i = 0; i < 3; ++i) {
        cin >> stack_on_queue; // Демонстрація зовнішнього дружнього вводу
    }

    cout << "Стек: " << stack_on_queue << endl; // Демонстрація внутрішнього виводу
    stack_on_queue.push(99); // Демонстрація методів
    cout << "Після push(99): " << stack_on_queue << endl;
    cout << "pop(): " << stack_on_queue.pop() << "\n\n";

    //  2: Стек дійсних чисел (double) на базі списку-деки (ListDeque)
    cout << "=== 2. Stack<double, ListDeque> ===" << endl;
    Stack<double, ListDeque> stack_on_deque;

    stack_on_deque.push(1.1); // Демонстрація методів
    stack_on_deque.push(2.2);

    cout << "Стек: " << stack_on_deque << endl;
    cout << "pop(): " << stack_on_deque.pop() << endl;

    // Виклик всіх методів (включаючи ітератори)
    cout << "\n=== 3. Демонстрація ітератора (ArrayQueue) ===" << endl;
    ArrayQueue<int> q;
    q.push_back(10); q.push_back(20);
    for (ArrayQueue<int>::iterator it = q.begin(); it != q.end(); ++it) {
        cout << *it << " "; // Перевірка роботи ітератора
    }
    cout << endl;

    return 0;
}