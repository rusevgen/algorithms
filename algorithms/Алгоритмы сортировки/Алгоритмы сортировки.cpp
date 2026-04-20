// ============================================================
//  Сортировки: Пузырёк, Вставками, Выбором
// ============================================================
//  Сложность:
//    Bubble:    O(n²) время,  O(1) память
//    Insertion: O(n²) время,  O(1) память  (хорош для почти-sorted)
//    Selection: O(n²) время,  O(1) память
// ============================================================

#include <iostream>
#include <vector>
#include <algorithm>

void print(const std::vector<int>& v, const std::string& label = "") {
    if (!label.empty()) std::cout << label << ": ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

// ── Пузырёк ─────────────────────────────────────────────────
void bubbleSort(std::vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n-1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n-i-1; ++j) {
            if (a[j] > a[j+1]) {
                std::swap(a[j], a[j+1]);
                swapped = true;
            }
        }
        if (!swapped) break;    // уже отсортирован
    }
}

// ── Вставками ────────────────────────────────────────────────
void insertionSort(std::vector<int>& a) {
    int n = a.size();
    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j+1] = a[j];
            --j;
        }
        a[j+1] = key;
    }
}

// ── Выбором ──────────────────────────────────────────────────
void selectionSort(std::vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n-1; ++i) {
        int minIdx = i;
        for (int j = i+1; j < n; ++j)
            if (a[j] < a[minIdx]) minIdx = j;
        std::swap(a[i], a[minIdx]);
    }
}

int main() {
    std::vector<int> orig = {64, 34, 25, 12, 22, 11, 90};
    print(orig, "Исходный");

    auto a = orig;
    bubbleSort(a);
    print(a, "Пузырёк");

    a = orig;
    insertionSort(a);
    print(a, "Вставками");

    a = orig;
    selectionSort(a);
    print(a, "Выбором");

    return 0;
}
// Компиляция: g++ -std=c++17 01_bubble_insertion_selection.cpp -o sort_basic