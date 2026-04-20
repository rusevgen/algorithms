// ============================================================
//  Структуры данных: Стек и Очередь
// ============================================================
//  Стек (LIFO):  push/pop/top — O(1)
//  Очередь (FIFO): push/pop/front — O(1) (циклический буфер)
//
//  Задачи-классики:
//    Стек:   скобочные выражения, монотонный стек
//    Очередь: BFS, скользящий минимум
// ============================================================

#include <iostream>
#include <stack>
#include <queue>
#include <deque>
#include <string>
#include <vector>

// ── 1. Проверка скобочной последовательности ─────────────────
bool isBalanced(const std::string& s) {
    std::stack<char> st;
    for (char c : s) {
        if (c=='(' || c=='[' || c=='{') st.push(c);
        else {
            if (st.empty()) return false;
            char top = st.top(); st.pop();
            if ((c==')' && top!='(') ||
                (c==']' && top!='[') ||
                (c=='}' && top!='{')) return false;
        }
    }
    return st.empty();
}

// ── 2. Монотонный стек: следующий больший элемент ────────────
std::vector<int> nextGreater(const std::vector<int>& a) {
    int n = a.size();
    std::vector<int> res(n, -1);
    std::stack<int> st;   // хранит индексы
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.top()] < a[i]) {
            res[st.top()] = a[i];
            st.pop();
        }
        st.push(i);
    }
    return res;
}

// ── 3. Стек с поддержкой O(1) минимума ───────────────────────
class MinStack {
    std::stack<int> data, mins;
public:
    void push(int val) {
        data.push(val);
        if (mins.empty() || val <= mins.top()) mins.push(val);
    }
    void pop() {
        if (data.top() == mins.top()) mins.pop();
        data.pop();
    }
    int top() const { return data.top(); }
    int getMin() const { return mins.top(); }
};

// ── 4. Скользящий минимум через деку ─────────────────────────
std::vector<int> slidingMin(const std::vector<int>& a, int k) {
    std::deque<int> dq;
    std::vector<int> res;
    for (int i = 0; i < (int)a.size(); ++i) {
        while (!dq.empty() && dq.front() < i-k+1) dq.pop_front();
        while (!dq.empty() && a[dq.back()] > a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k-1) res.push_back(a[dq.front()]);
    }
    return res;
}

void print(const std::vector<int>& v) {
    for (int x : v) std::cout << x << " "; std::cout << "\n";
}

int main() {
    std::cout << "=== Скобки ===\n";
    for (const std::string& s : {"()[]{}", "([)]", "{[]}"})
        std::cout << '"' << s << "\": " << (isBalanced(s) ? "OK" : "FAIL") << "\n";

    std::cout << "\n=== Следующий больший ===\n";
    std::vector<int> a = {4, 5, 2, 10, 8};
    print(nextGreater(a));     // 5 10 10 -1 -1

    std::cout << "\n=== MinStack ===\n";
    MinStack ms;
    for (int x : {5, 3, 7, 2, 4}) ms.push(x);
    std::cout << "Min: " << ms.getMin() << "\n";   // 2
    ms.pop(); ms.pop();
    std::cout << "Min: " << ms.getMin() << "\n";   // 3

    std::cout << "\n=== Скользящий минимум k=3 ===\n";
    print(slidingMin({1,3,-1,-3,5,3,6,7}, 3));  // -1 -3 -3 -3 3 3

    return 0;
}
// Компиляция: g++ -std=c++17 02_stack_queue.cpp -o stack_queue