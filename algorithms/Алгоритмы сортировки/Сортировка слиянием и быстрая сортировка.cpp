// ============================================================
//  Сортировки: Слиянием и Быстрая
// ============================================================
//  Сложность:
//    MergeSort:  O(n log n) время, O(n) память   — стабильная
//    QuickSort:  O(n log n) ср., O(n²) худший,  O(log n) память
// ============================================================

#include <iostream>
#include <vector>

void print(const std::vector<int>& v, const std::string& label = "") {
    if (!label.empty()) std::cout << label << ": ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

// ── Сортировка слиянием ──────────────────────────────────────
void merge(std::vector<int>& a, int l, int m, int r) {
    std::vector<int> left(a.begin()+l, a.begin()+m+1);
    std::vector<int> right(a.begin()+m+1, a.begin()+r+1);
    int i = 0, j = 0, k = l;
    while (i < (int)left.size() && j < (int)right.size())
        a[k++] = (left[i] <= right[j]) ? left[i++] : right[j++];
    while (i < (int)left.size())  a[k++] = left[i++];
    while (j < (int)right.size()) a[k++] = right[j++];
}

void mergeSort(std::vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m+1, r);
    merge(a, l, m, r);
}

// ── Быстрая сортировка ───────────────────────────────────────
// Схема разбиения Ломуто
int partition(std::vector<int>& a, int lo, int hi) {
    int pivot = a[hi];
    int i = lo - 1;
    for (int j = lo; j < hi; ++j) {
        if (a[j] <= pivot) {
            ++i;
            std::swap(a[i], a[j]);
        }
    }
    std::swap(a[i+1], a[hi]);
    return i + 1;
}

void quickSort(std::vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int p = partition(a, lo, hi);
    quickSort(a, lo, p-1);
    quickSort(a, p+1, hi);
}

int main() {
    std::vector<int> orig = {38, 27, 43, 3, 9, 82, 10};
    print(orig, "Исходный");

    auto a = orig;
    mergeSort(a, 0, a.size()-1);
    print(a, "Слиянием");

    a = orig;
    quickSort(a, 0, a.size()-1);
    print(a, "Быстрая");

    return 0;
}
// Компиляция: g++ -std=c++17 02_merge_quick_sort.cpp -o merge_quick