// ============================================================
//  Поиск: Бинарный поиск + Два указателя
// ============================================================
//  Сложность:
//    Бинарный поиск: O(log n) — массив должен быть отсортирован
//    Два указателя:  O(n)     — мощная техника для задач на массивах
// ============================================================

#include <iostream>
#include <vector>
#include <algorithm>

// ── Бинарный поиск (базовый) ─────────────────────────────────
// Возвращает индекс или -1
int binarySearch(const std::vector<int>& a, int target) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;  // безопасно от переполнения!
        if      (a[mid] == target) return mid;
        else if (a[mid] <  target) lo = mid + 1;
        else                       hi = mid - 1;
    }
    return -1;
}

// ── Нижняя граница (lower_bound) — первый >= target ──────────
int lowerBound(const std::vector<int>& a, int target) {
    int lo = 0, hi = a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < target) lo = mid + 1;
        else                  hi = mid;
    }
    return lo;
}

// ── Верхняя граница (upper_bound) — первый > target ──────────
int upperBound(const std::vector<int>& a, int target) {
    int lo = 0, hi = a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] <= target) lo = mid + 1;
        else                   hi = mid;
    }
    return lo;
}

// ── Два указателя: пара с заданной суммой ────────────────────
// Массив должен быть отсортирован. O(n)
bool twoSum(const std::vector<int>& a, int target) {
    int l = 0, r = (int)a.size() - 1;
    while (l < r) {
        int s = a[l] + a[r];
        if      (s == target) { std::cout << "Пара: " << a[l] << " + " << a[r] << "\n"; return true; }
        else if (s < target)  ++l;
        else                  --r;
    }
    return false;
}

// ── Два указателя: длина наименьшего подмассива с суммой >= S ─
int minSubarrayLen(const std::vector<int>& a, int S) {
    int n = a.size(), minLen = INT_MAX, sum = 0, l = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (sum >= S) {
            minLen = std::min(minLen, r - l + 1);
            sum -= a[l++];
        }
    }
    return minLen == INT_MAX ? 0 : minLen;
}

int main() {
    std::vector<int> sorted = {1, 3, 5, 7, 9, 11, 13, 15};

    std::cout << "=== Бинарный поиск ===\n";
    std::cout << "Поиск 7: индекс " << binarySearch(sorted, 7) << "\n";
    std::cout << "Поиск 6: индекс " << binarySearch(sorted, 6) << "\n";

    std::cout << "\n=== Границы ===\n";
    std::vector<int> arr = {1, 2, 2, 2, 3, 4};
    std::cout << "lower_bound(2) = " << lowerBound(arr, 2) << "\n";  // 1
    std::cout << "upper_bound(2) = " << upperBound(arr, 2) << "\n";  // 4

    std::cout << "\n=== Два указателя ===\n";
    std::vector<int> a = {1, 4, 6, 8, 11, 15};
    twoSum(a, 17);  // 6 + 11

    std::vector<int> b = {2, 3, 1, 2, 4, 3};
    std::cout << "Мин. подмассив с суммой >= 7: длина " << minSubarrayLen(b, 7) << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 01_binary_search_two_pointers.cpp -o search