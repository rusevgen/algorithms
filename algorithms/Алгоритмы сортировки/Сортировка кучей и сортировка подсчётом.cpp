// ============================================================
//  Сортировки: Пирамидальная и Подсчётом
// ============================================================
//  Сложность:
//    HeapSort:     O(n log n) время, O(1) память  — не стабильная
//    CountingSort: O(n + k)   время, O(k) память  — только целые
// ============================================================

#include <iostream>
#include <vector>
#include <algorithm>

void print(const std::vector<int>& v, const std::string& label) {
    std::cout << label << ": ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

// ── Пирамидальная сортировка (HeapSort) ──────────────────────
void heapify(std::vector<int>& a, int n, int root) {
    int largest = root;
    int l = 2*root + 1, r = 2*root + 2;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != root) {
        std::swap(a[root], a[largest]);
        heapify(a, n, largest);
    }
}

void heapSort(std::vector<int>& a) {
    int n = a.size();
    // Строим max-heap
    for (int i = n/2 - 1; i >= 0; --i)
        heapify(a, n, i);
    // Извлекаем элементы
    for (int i = n-1; i > 0; --i) {
        std::swap(a[0], a[i]);
        heapify(a, i, 0);
    }
}

// ── Сортировка подсчётом (Counting Sort) ──────────────────────
void countingSort(std::vector<int>& a) {
    if (a.empty()) return;
    int maxVal = *std::max_element(a.begin(), a.end());
    int minVal = *std::min_element(a.begin(), a.end());
    int range  = maxVal - minVal + 1;

    std::vector<int> count(range, 0);
    for (int x : a) count[x - minVal]++;

    int idx = 0;
    for (int i = 0; i < range; ++i)
        while (count[i]-- > 0)
            a[idx++] = i + minVal;
}

int main() {
    std::vector<int> orig = {12, 11, 13, 5, 6, 7};
    print(orig, "Исходный");

    auto a = orig;
    heapSort(a);
    print(a, "Пирамидальная");

    // Counting sort работает лучше на малых диапазонах
    std::vector<int> b = {4, 2, 2, 8, 3, 3, 1};
    print(b, "До подсчётной");
    countingSort(b);
    print(b, "Подсчётом");

    return 0;
}
// Компиляция: g++ -std=c++17 03_heap_counting_sort.cpp -o heap_counting