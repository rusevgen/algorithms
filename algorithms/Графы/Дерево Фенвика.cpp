// ============================================================
//  Структуры данных: Дерево Фенвика (BIT / Binary Indexed Tree)
// ============================================================
//  Сложность:
//    Обновление точки: O(log n)
//    Запрос префиксной суммы: O(log n)
//  Преимущество: проще дерева отрезков, меньше памяти
// ============================================================

#include <iostream>
#include <vector>

class FenwickTree {
    int n;
    std::vector<long long> tree;

public:
    explicit FenwickTree(int n) : n(n), tree(n+1, 0) {}

    FenwickTree(const std::vector<int>& a) : FenwickTree(a.size()) {
        for (int i = 0; i < (int)a.size(); ++i)
            update(i+1, a[i]);
    }

    // Прибавить delta к позиции i (1-indexed)
    void update(int i, long long delta) {
        for (; i <= n; i += i & (-i))  // i & (-i) — младший бит
            tree[i] += delta;
    }

    // Сумма на префиксе [1..i]
    long long prefix(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & (-i))
            s += tree[i];
        return s;
    }

    // Сумма на отрезке [l..r] (1-indexed)
    long long query(int l, int r) const { return prefix(r) - prefix(l-1); }

    // Точечное присваивание
    void set(int i, long long val) { update(i, val - query(i, i)); }

    // Нижняя граница (k-й по сумме) — O(log n)
    int kth(long long k) const {
        int pos = 0;
        for (int pw = 1 << 20; pw; pw >>= 1)
            if (pos + pw <= n && tree[pos + pw] < k) {
                pos += pw;
                k -= tree[pos];
            }
        return pos + 1;
    }
};

// ── 2D Дерево Фенвика ─────────────────────────────────────────
class Fenwick2D {
    int n, m;
    std::vector<std::vector<long long>> tree;
public:
    Fenwick2D(int n, int m) : n(n), m(m), tree(n+1, std::vector<long long>(m+1, 0)) {}

    void update(int x, int y, long long delta) {
        for (int i = x; i <= n; i += i & -i)
            for (int j = y; j <= m; j += j & -j)
                tree[i][j] += delta;
    }

    long long prefix(int x, int y) const {
        long long s = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j)
                s += tree[i][j];
        return s;
    }

    long long query(int x1, int y1, int x2, int y2) const {
        return prefix(x2,y2) - prefix(x1-1,y2) - prefix(x2,y1-1) + prefix(x1-1,y1-1);
    }
};

int main() {
    std::cout << "=== Дерево Фенвика ===\n";
    std::vector<int> a = {1, 2, 3, 4, 5, 6, 7, 8};
    FenwickTree bit(a);

    std::cout << "sum[1..5] = " << bit.query(1, 5) << "\n";  // 15
    std::cout << "sum[3..7] = " << bit.query(3, 7) << "\n";  // 25

    bit.update(3, 10);   // arr[3] += 10 → arr[3] = 13
    std::cout << "После update(3, +10): sum[1..5] = " << bit.query(1, 5) << "\n";  // 25

    std::cout << "\n=== 2D Дерево Фенвика ===\n";
    Fenwick2D bit2(4, 4);
    bit2.update(1, 1, 5);
    bit2.update(2, 2, 3);
    bit2.update(3, 3, 7);
    std::cout << "sum[1..3][1..3] = " << bit2.query(1,1,3,3) << "\n";  // 15

    return 0;
}
// Компиляция: g++ -std=c++17 05_fenwick_tree.cpp -o fenwick