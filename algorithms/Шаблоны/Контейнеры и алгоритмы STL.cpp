// ============================================================
//  STL: Контейнеры и алгоритмы
// ============================================================
//  Ключевые концепции:
//    - vector, list, deque
//    - map, unordered_map, set
//    - Алгоритмы STL: sort, find, transform, accumulate
//    - Итераторы и диапазоны
// ============================================================

#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include <set>
#include <multiset>
#include <queue>
#include <stack>
#include <algorithm>
#include <numeric>
#include <functional>
#include <string>

void demoVector() {
    std::cout << "\n=== vector ===\n";
    std::vector<int> v = {5, 1, 4, 2, 3};
    v.push_back(6);
    std::sort(v.begin(), v.end());
    std::cout << "sorted: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // Алгоритмы STL
    std::cout << "sum=" << std::accumulate(v.begin(), v.end(), 0) << "\n";
    std::cout << "max=" << *std::max_element(v.begin(), v.end()) << "\n";

    // transform (умножить на 2)
    std::vector<int> v2(v.size());
    std::transform(v.begin(), v.end(), v2.begin(), [](int x){ return x*2; });
    std::cout << "×2: ";
    for (int x : v2) std::cout << x << " ";
    std::cout << "\n";

    // erase-remove idiom
    v.erase(std::remove_if(v.begin(), v.end(), [](int x){ return x%2==0; }), v.end());
    std::cout << "нечётные: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

void demoMap() {
    std::cout << "\n=== map / unordered_map ===\n";
    // Подсчёт частоты слов
    std::string text = "apple banana apple cherry banana apple";
    std::unordered_map<std::string, int> freq;
    std::string word;
    for (char c : text) {
        if (c == ' ') { if (!word.empty()) { freq[word]++; word.clear(); } }
        else word += c;
    }
    if (!word.empty()) freq[word]++;

    // Вывод в отсортированном порядке через map
    std::map<std::string, int> sorted_freq(freq.begin(), freq.end());
    for (auto& [w, cnt] : sorted_freq)
        std::cout << w << ": " << cnt << "\n";
}

void demoSet() {
    std::cout << "\n=== set / multiset ===\n";
    std::set<int> s = {3, 1, 4, 1, 5, 9, 2, 6};  // дубликаты удаляются
    std::cout << "set: ";
    for (int x : s) std::cout << x << " ";

    std::multiset<int> ms = {3, 1, 4, 1, 5, 9, 2, 6};
    std::cout << "\nmultiset кол-во 1: " << ms.count(1) << "\n";

    // lower_bound / upper_bound
    auto lo = s.lower_bound(4);
    auto hi = s.upper_bound(6);
    std::cout << "Элементы [4..6]: ";
    for (auto it = lo; it != hi; ++it) std::cout << *it << " ";
    std::cout << "\n";
}

void demoPriorityQueue() {
    std::cout << "\n=== priority_queue ===\n";
    // max-heap (по умолчанию)
    std::priority_queue<int> maxpq;
    for (int x : {3,1,4,1,5,9,2,6}) maxpq.push(x);
    std::cout << "max-heap: ";
    while (!maxpq.empty()) { std::cout << maxpq.top() << " "; maxpq.pop(); }

    // min-heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> minpq;
    for (int x : {3,1,4,1,5,9,2,6}) minpq.push(x);
    std::cout << "\nmin-heap: ";
    while (!minpq.empty()) { std::cout << minpq.top() << " "; minpq.pop(); }
    std::cout << "\n";
}

int main() {
    demoVector();
    demoMap();
    demoSet();
    demoPriorityQueue();
    return 0;
}
// Компиляция: g++ -std=c++17 01_stl_containers.cpp -o stl