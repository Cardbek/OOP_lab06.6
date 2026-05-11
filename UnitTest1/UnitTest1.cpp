#include "pch.h"
#include "CppUnitTest.h"
#include <sstream>
#include <stdexcept>
#include "../lab6.6/ArrayQueue.h" 
#include "../lab6.6/ListDeque.h"
#include "../lab6.6/Stack.h"
#include "../lab6.6/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestArrayQueue_PushPopAndSize)
        {
            ArrayQueue<int> q;
            Assert::IsTrue(q.empty());
            Assert::AreEqual<size_t>(0, q.size());

            q.push_back(10);
            q.push_back(20);
            q.push_back(30);

            Assert::IsFalse(q.empty());
            Assert::AreEqual<size_t>(3, q.size());

            // Перевірка FIFO
            Assert::AreEqual(10, q.pop_front());
            Assert::AreEqual(20, q.pop_front());
            Assert::AreEqual<size_t>(1, q.size());
        }

        TEST_METHOD(TestArrayQueue_Resize)
        {
            ArrayQueue<int> q(2); // Початковий розмір 2
            q.push_back(1);
            q.push_back(2);
            q.push_back(3); // Тут має спрацювати resize()
            q.push_back(4);

            Assert::AreEqual<size_t>(4, q.size());
            Assert::AreEqual(1, q.pop_front());
            Assert::AreEqual(2, q.pop_front());
        }

        TEST_METHOD(TestArrayQueue_ExceptionOnEmpty)
        {
            ArrayQueue<int> q;
            // Перевіряємо, чи кидається виняток out_of_range
            Assert::ExpectException<std::out_of_range>([&] { q.pop_front(); });
        }

        // ==========================================
        // Тести для Завдання 19: ListDeque
        // ==========================================
        TEST_METHOD(TestListDeque_PushPopBothEnds)
        {
            ListDeque<int> d;

            d.push_back(20);
            d.push_front(10); // [10, 20]
            d.push_back(30);  // [10, 20, 30]

            Assert::AreEqual<size_t>(3, d.size());

            // Перевіряємо з обох боків
            Assert::AreEqual(10, d.pop_front()); // [20, 30]
            Assert::AreEqual(30, d.pop_back());  // [20]
            Assert::AreEqual<size_t>(1, d.size());
            Assert::AreEqual(20, d.pop_front()); // []

            Assert::IsTrue(d.empty());
        }

        // ==========================================
        // Тести для Основного Завдання: Stack
        // ==========================================
        TEST_METHOD(TestStack_OnListDeque)
        {
            Stack<double, ListDeque> s;
            Assert::IsTrue(s.empty());

            s.push(1.1);
            s.push(2.2);
            s.push(3.3);

            // Перевірка LIFO
            Assert::AreEqual(3.3, s.pop());
            Assert::AreEqual(2.2, s.pop());
            Assert::AreEqual<size_t>(1, s.size());
        }

        TEST_METHOD(TestStack_OnArrayQueue_Specialization)
        {
            // Цей тест перевіряє нашу спеціалізацію стеку,
            // де ми "прокручуємо" чергу для імітації стеку.
            Stack<int, ArrayQueue> s;

            s.push(100);
            s.push(200);
            s.push(300);

            Assert::AreEqual<size_t>(3, s.size());

            // Має дотримуватись принцип LIFO
            Assert::AreEqual(300, s.pop());
            Assert::AreEqual(200, s.pop());
            Assert::AreEqual(100, s.pop());

            Assert::IsTrue(s.empty());
        }

        // ==========================================
        // Тести для Ітераторів та Потоків (I/O)
        // ==========================================
        TEST_METHOD(TestIterators)
        {
            ArrayQueue<int> q;
            q.push_back(1);
            q.push_back(2);
            q.push_back(3);

            int sum = 0;
            for (ArrayQueue<int>::iterator it = q.begin(); it != q.end(); ++it) {
                sum += *it;
            }
            Assert::AreEqual(6, sum);
        }

        TEST_METHOD(TestStreams_IO)
        {
            Stack<int, ArrayQueue> s;
            std::stringstream ss_in("42 15");

            // Тестуємо ввід (operator>>)
            ss_in >> s; // читаємо 42
            ss_in >> s; // читаємо 15

            Assert::AreEqual<size_t>(2, s.size());
            Assert::AreEqual(15, s.pop()); // Останнім прийшов 15

            // Тестуємо вивід (operator<<)
            s.push(99);
            std::stringstream ss_out;
            ss_out << s;

            // Очікуваний вивід залежить від того, як відформатовано (через пробіли)
            // Зараз в стеку 42 і 99. Для ArrayQueue-спеціалізації вони лежать так, що 99 - перший на вихід.
            // Якщо стек виводить чергу як є, то вивід буде "99 42 "
            std::string result = ss_out.str();
            Assert::IsTrue(result.find("99") != std::string::npos);
            Assert::IsTrue(result.find("42") != std::string::npos);
        }
    };
}