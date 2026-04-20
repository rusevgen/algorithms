// ============================================================
//  Структуры данных: Дерево отрезков (Segment Tree)
// ============================================================
//  Сложность:
//    Построение: O(n)
//    Запрос / обновление: O(log n)
//  Применение: RSQ (sum), RMQ (min/max), lazy propagation
// ============================================================

#include <iostream>
#include <vector>
#include <functional>
#include <climits>

// ── Универсальное дерево отрезков ────────────────────────────
template<typename T, typename Combine>
class SegmentTree {
    int n;
    std::vector<T> tree;
    T identity;
    Combine combine;

    void build(const std::vector<T>& a, int node, int lo, int hi) {
        if (lo == hi) { tree[node] = a[lo]; return; }
        int mid = (lo + hi) / 2;
        build(a, 2*node, lo, mid);
        build(a, 2*node+1, mid+1, hi);
        tree[node] = combine(tree[2*node], tree[2*node+1]);
    }

    T query(int node, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return identity;
        if (l <= lo && hi <= r) return tree[node];
        int mid = (lo + hi) / 2;
        return combine(query(2*node, lo, mid, l, r),
                       query(2*node+1, mid+1, hi, l, r));
    }

    void update(int node, int lo, int hi, int pos, T val) {
        if (lo == hi) { tree[node] = val; return; }
        int mid = (lo + hi) / 2;
        if (pos <= mid) update(2*node, lo, mid, pos, val);
        else            update(2*node+1, mid+1, hi, pos, val);
        tree[node] = combine(tree[2*node], tree[2*node+1]);
    }

public:
    SegmentTree(const std::vector<T>& a, T identity, Combine combine)
        : n(a.size()), tree(4*a.size()), identity(identity), combine(combine) {
        build(a, 1, 0, n-1);
    }

    T query(int l, int r)         { return query(1, 0, n-1, l, r); }
    void update(int pos, T val)   { update(1, 0, n-1, pos, val); }
};

// ── Дерево отрезков с lazy propagation (прибавление на отрезке) ──
class LazySegTree {
    int n;
    std::vector<long long> tree, lazy;

    void push(int node) {
        if (lazy[node]) {
            tree[2*node]   += lazy[node];
            tree[2*node+1] += lazy[node];
            lazy[2*node]   += lazy[node];
            lazy[2*node+1] += lazy[node];
            lazy[node] = 0;
        }
    }

    void build(const std::vector<int>& a, int node, int lo, int hi) {
        if (lo == hi) { tree[node] = a[lo]; return; }
        int mid = (lo+hi)/2;
        build(a, 2*node, lo, mid); build(a, 2*node+1, mid+1, hi);
        tree[node] = tree[2*node] + tree[2*node+1];
    }

    long long query(int node, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return tree[node];
        push(node);
        int mid = (lo+hi)/2;
        return query(2*node, lo, mid, l, r) + query(2*node+1, mid+1, hi, l, r);
    }

    void add(int node, int lo, int hi, int l, int r, long long val) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { tree[node] += val; lazy[node] += val; return; }
        push(node);
        int mid = (lo+hi)/2;
        add(2*node, lo, mid, l, r, val); add(2*node+1, mid+1, hi, l, r, val);
        tree[node] = tree[2*node] + tree[2*node+1];
    }

public:
    LazySegTree(const std::vector<int>& a)
        : n(a.size()), tree(4*a.size(), 0), lazy(4*a.size(), 0) {
        build(a, 1, 0, n-1);
    }

    long long query(int l, int r) { return query(1, 0, n-1, l, r); }
    void add(int l, int r, long long val) { add(1, 0, n-1, l, r, val); }
};

int main() {
    std::vector<int> a = {1, 3, 5, 7, 9, 11};

    // Sum tree
    SegmentTree<int, std::plus<int>> sumTree(a, 0, std::plus<int>{});
    std::cout << "=== Сумма на отрезке ===\n";
    std::cout << "sum[0..4] = " << sumTree.query(0, 4) << "\n";  // 25
    sumTree.update(2, 10);
    std::cout << "После update[2]=10: sum[0..4] = " << sumTree.query(0, 4) << "\n";  // 30

    // Min tree
    SegmentTree<int, decltype([](int a, int b){ return std::min(a,b); })>
        minTree(a, INT_MAX, [](int a, int b){ return std::min(a,b); });
    std::cout << "\n=== Минимум на отрезке ===\n";
    std::cout << "min[1..4] = " << minTree.query(1, 4) << "\n";  // 3

    // Lazy
    std::cout << "\n=== Lazy: прибавление на отрезке ===\n";
    LazySegTree lazy(a);
    std::cout << "sum[0..5] = " << lazy.query(0, 5) << "\n";  // 36
    lazy.add(1, 3, 10);
    std::cout << "После add[1..3]+=10: sum[0..5] = " << lazy.query(0, 5) << "\n";  // 66

    return 0;
}
// Компиляция: g++ -std=c++17 04_segment_tree.cpp -o segtree