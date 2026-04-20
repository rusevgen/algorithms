// ============================================================
//  Графы: DSU / Union-Find (Система непересекающихся множеств)
// ============================================================
//  Сложность: O(α(n)) ≈ O(1) за операцию (с path compression + rank)
//  Применение:
//    - Алгоритм Краскала (MST)
//    - Компоненты связности в динамическом графе
//    - Цикл в графе
// ============================================================

#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

struct DSU {
    std::vector<int> parent, rank_, size_;

    DSU(int n) : parent(n), rank_(n, 0), size_(n, 1) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    // Path compression
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    // Union by rank
    bool unite(int x, int y) {
        x = find(x); y = find(y);
        if (x == y) return false;   // уже в одном множестве
        if (rank_[x] < rank_[y]) std::swap(x, y);
        parent[y] = x;
        size_[x] += size_[y];
        if (rank_[x] == rank_[y]) ++rank_[x];
        return true;
    }

    bool connected(int x, int y) { return find(x) == find(y); }
    int  compSize(int x)          { return size_[find(x)]; }
    int  numComponents()          {
        int cnt = 0;
        for (int i = 0; i < (int)parent.size(); ++i)
            if (find(i) == i) ++cnt;
        return cnt;
    }
};

// ── Алгоритм Краскала (MST) ───────────────────────────────────
struct Edge { int u, v, w; };

long long kruskal(int n, std::vector<Edge>& edges) {
    std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b){ return a.w < b.w; });
    DSU dsu(n);
    long long totalWeight = 0;
    int edgesUsed = 0;
    std::cout << "MST рёбра:\n";
    for (auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            std::cout << "  " << e.u << " -- " << e.v << " (вес " << e.w << ")\n";
            totalWeight += e.w;
            if (++edgesUsed == n-1) break;
        }
    }
    return totalWeight;
}

int main() {
    DSU dsu(6);
    dsu.unite(0, 1);
    dsu.unite(1, 2);
    dsu.unite(3, 4);

    std::cout << "=== DSU ===\n";
    std::cout << "0 и 2 связаны: " << dsu.connected(0,2) << "\n";  // 1
    std::cout << "0 и 3 связаны: " << dsu.connected(0,3) << "\n";  // 0
    std::cout << "Компонент: " << dsu.numComponents() << "\n";      // 3
    std::cout << "Размер компоненты {0}: " << dsu.compSize(0) << "\n"; // 3

    std::cout << "\n=== Краскал MST ===\n";
    std::vector<Edge> edges = {
        {0,1,4},{0,2,3},{1,2,1},{1,3,2},{2,3,4},{3,4,2},{4,5,6},{3,5,3}
    };
    long long mstWeight = kruskal(6, edges);
    std::cout << "Суммарный вес MST: " << mstWeight << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 04_dsu_kruskal.cpp -o dsu