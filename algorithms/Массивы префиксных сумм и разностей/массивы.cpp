// ============================================================
//  Алгоритмы: Префиксные суммы и Массив разностей
// ============================================================
//  Сложность:
//    Построение: O(n)
//    Запрос суммы [l..r]: O(1)
//    Обновление отрезка (разностный): O(1)
//  Применение:
//    - RSQ (Range Sum Query)
//    - Массовые прибавления к отрезку
//    - 2D префиксные суммы
// ============================================================

#include <iostream>
#include <vector>
#include <algorithm>

// ── 1. Одномерные префиксные суммы ───────────────────────────
class PrefixSum {
    std::vector<long long> ps;
public:
    explicit PrefixSum(const std::vector<int>& a) : ps(a.size()+1, 0) {
        for (int i = 0; i < (int)a.size(); ++i)
            ps[i+1] = ps[i] + a[i];
    }

    // Сумма a[l..r] (0-indexed)
    long long query(int l, int r) const { return ps[r+1] - ps[l]; }
};

// ── 2. Массив разностей (Difference Array) ────────────────────
// Позволяет за O(1) прибавлять val к a[l..r]
// Затем одним проходом O(n) восстановить массив
class DifferenceArray {
    std::vector<long long> diff;
    int n;
public:
    explicit DifferenceArray(const std::vector<int>& a)
        : diff(a.size()+1, 0), n(a.size()) {
        for (int i = 0; i < n; ++i) diff[i] = a[i];
        for (int i = n-1; i >= 1; --i) diff[i] -= diff[i-1]; // для инициализации не нужно, но для ясности
    }

    DifferenceArray(int n, long long init = 0) : diff(n+1, 0), n(n) {
        diff[0] = init;
    }

    // Прибавить val к a[l..r] (0-indexed)
    void add(int l, int r, long long val) {
        diff[l]   += val;
        diff[r+1] -= val;
    }

    // Восстановить массив
    std::vector<long long> build() const {
        std::vector<long long> a(n);
        a[0] = diff[0];
        for (int i = 1; i < n; ++i)
            a[i] = a[i-1] + diff[i];
        return a;
    }
};

// ── 3. 2D Префиксные суммы ────────────────────────────────────
class PrefixSum2D {
    std::vector<std::vector<long long>> ps;
public:
    PrefixSum2D(const std::vector<std::vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        ps.assign(n+1, std::vector<long long>(m+1, 0));
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                ps[i][j] = grid[i-1][j-1]
                          + ps[i-1][j] + ps[i][j-1] - ps[i-1][j-1];
    }

    // Сумма прямоугольника (r1,c1) .. (r2,c2) — 0-indexed
    long long query(int r1, int c1, int r2, int c2) const {
        return ps[r2+1][c2+1] - ps[r1][c2+1] - ps[r2+1][c1] + ps[r1][c1];
    }
};

int main() {
    std::cout << "=== Префиксные суммы 1D ===\n";
    std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
    PrefixSum ps(a);
    std::cout << "sum[0..4] = " << ps.query(0, 4) << "\n";  // 14
    std::cout << "sum[2..6] = " << ps.query(2, 6) << "\n";  // 21
    std::cout << "sum[0..7] = " << ps.query(0, 7) << "\n";  // 31

    std::cout << "\n=== Массив разностей ===\n";
    // a = [0,0,0,0,0,0]
    // +10 на [1..4], +5 на [2..5], -3 на [0..3]
    DifferenceArray da(6);
    da.add(1, 4, 10);
    da.add(2, 5, 5);
    da.add(0, 3, -3);
    auto result = da.build();
    std::cout << "Результат: ";
    for (long long x : result) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\n=== 2D Префиксные суммы ===\n";
    std::vector<std::vector<int>> grid = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9,10,11,12}
    };
    PrefixSum2D ps2d(grid);
    // Прямоугольник (0,0)..(1,1): 1+2+5+6 = 14
    std::cout << "sum(0,0)..(1,1) = " << ps2d.query(0,0,1,1) << "\n";
    // Прямоугольник (1,1)..(2,3): 6+7+8+10+11+12 = 54
    std::cout << "sum(1,1)..(2,3) = " << ps2d.query(1,1,2,3) << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 03_prefix_sum_diff_array.cpp -o prefix