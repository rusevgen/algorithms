// ============================================================
//  Шаблоны (Templates): Функции и Классы
// ============================================================
//  Ключевые концепции:
//    - Шаблонные функции
//    - Шаблонные классы
//    - Специализации
//    - Variadic templates
//    - SFINAE / concepts (C++20)
// ============================================================

#include <iostream>
#include <vector>
#include <string>
#include <type_traits>
#include <algorithm>

// ── 1. Шаблонная функция ─────────────────────────────────────
template<typename T>
T myMax(T a, T b) { return a > b ? a : b; }

template<typename T>
void mySort(std::vector<T>& v) {
    std::sort(v.begin(), v.end());
}

// ── 2. Шаблонный класс: Стек ──────────────────────────────────
template<typename T, int MaxSize = 100>
class Stack {
    T data[MaxSize];
    int top_ = -1;
public:
    void push(const T& val) {
        if (top_ >= MaxSize-1) throw std::overflow_error("Стек переполнен");
        data[++top_] = val;
    }
    void pop() { if (top_ >= 0) --top_; }
    T& top()   { return data[top_]; }
    bool empty() const { return top_ < 0; }
    int  size()  const { return top_ + 1; }
};

// ── 3. Специализация шаблона ─────────────────────────────────
template<typename T>
T absolute(T x) { return x < T(0) ? -x : x; }

// Специализация для bool — бессмысленный abs, просто пример
template<>
bool absolute<bool>(bool x) { return x; }

// ── 4. Variadic Templates ─────────────────────────────────────
template<typename T>
T sum(T t) { return t; }

template<typename T, typename... Rest>
T sum(T first, Rest... rest) { return first + sum(rest...); }

// ── 5. Печать любого контейнера ───────────────────────────────
template<typename Container>
void printAll(const Container& c, const std::string& sep = " ") {
    bool first = true;
    for (const auto& x : c) {
        if (!first) std::cout << sep;
        std::cout << x;
        first = false;
    }
    std::cout << "\n";
}

// ── 6. Concept-style ограничение (C++20) ──────────────────────
template<typename T>
requires std::is_arithmetic_v<T>
T clamp(T val, T lo, T hi) { return std::max(lo, std::min(hi, val)); }

int main() {
    std::cout << "=== Шаблонные функции ===\n";
    std::cout << "max(3,5)   = " << myMax(3, 5) << "\n";
    std::cout << "max(3.1,5.7)= " << myMax(3.1, 5.7) << "\n";
    std::cout << "max('a','z')= " << myMax('a', 'z') << "\n";

    std::cout << "\n=== Шаблонный стек ===\n";
    Stack<int, 5> si;
    si.push(10); si.push(20); si.push(30);
    std::cout << "top=" << si.top() << " size=" << si.size() << "\n";
    si.pop();
    std::cout << "После pop: top=" << si.top() << "\n";

    Stack<std::string> ss;
    ss.push("hello"); ss.push("world");
    std::cout << "String стек top: " << ss.top() << "\n";

    std::cout << "\n=== Variadic ===\n";
    std::cout << "sum(1,2,3,4,5) = " << sum(1, 2, 3, 4, 5) << "\n";
    std::cout << "sum(1.1,2.2)   = " << sum(1.1, 2.2) << "\n";

    std::cout << "\n=== printAll ===\n";
    std::vector<int> v = {5, 3, 1, 4, 2};
    mySort(v);
    printAll(v, ", ");

    std::cout << "\n=== Clamp ===\n";
    std::cout << "clamp(15, 0, 10) = " << clamp(15, 0, 10) << "\n";
    std::cout << "clamp(-5, 0, 10) = " << clamp(-5, 0, 10) << "\n";

    return 0;
}
// Компиляция: g++ -std=c++20 01_templates.cpp -o templates