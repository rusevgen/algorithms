// ============================================================
//  Графы: Мосты, Точки сочленения, Беллман-Форд
// ============================================================
//  Сложность:
//    Мосты/ТС:     O(V + E)  — алгоритм Тарьяна
//    Беллман-Форд: O(V * E)  — работает с отрицательными рёбрами
// ============================================================

#include <iostream>
#include <vector>
#include <climits>

using Graph = std::vector<std::vector<std::pair<int,int>>>;  // {сосед, индекс ребра}

// ── 1. Поиск мостов (алгоритм Тарьяна) ───────────────────────
struct BridgeFinder {
    int n, timer = 0;
    std::vector<int> disc, low;
    std::vector<bool> visited;
    std::vector<std::pair<int,int>> bridges;

    BridgeFinder(int n) : n(n), disc(n,-1), low(n,0), visited(n,false) {}

    void dfs(const Graph& g, int v, int parentEdge) {
        visited[v] = disc[v] = low[v] = timer++;
        for (auto [u, eid] : g[v]) {
            if (eid == parentEdge) continue;
            if (visited[u]) {
                low[v] = std::min(low[v], disc[u]);
            } else {
                dfs(g, u, eid);
                low[v] = std::min(low[v], low[u]);
                if (low[u] > disc[v])
                    bridges.push_back({v, u});
            }
        }
    }

    void find(const Graph& g) {
        for (int i = 0; i < n; ++i)
            if (!visited[i]) dfs(g, i, -1);
    }
};

// ── 2. Беллман-Форд (с обнаружением отрицательных циклов) ─────
struct Edge { int u, v, w; };

std::vector<int> bellmanFord(int n, int src, const std::vector<Edge>& edges, bool& hasNegCycle) {
    std::vector<int> dist(n, INT_MAX);
    dist[src] = 0;

    // n-1 релаксаций
    for (int iter = 0; iter < n-1; ++iter) {
        bool updated = false;
        for (const auto& e : edges) {
            if (dist[e.u] != INT_MAX && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                updated = true;
            }
        }
        if (!updated) break;
    }

    // Проверка на отрицательный цикл
    hasNegCycle = false;
    for (const auto& e : edges) {
        if (dist[e.u] != INT_MAX && dist[e.u] + e.w < dist[e.v]) {
            hasNegCycle = true;
            break;
        }
    }

    return dist;
}

int main() {
    std::cout << "=== Мосты (алгоритм Тарьяна) ===\n";
    // Граф: 0-1-2-0 (треугольник) + 2-3-4 (цепочка)
    // Рёбра 2-3 и 3-4 — мосты
    int n = 5;
    Graph g(n);
    int eid = 0;
    auto addEdge = [&](int u, int v) {
        g[u].push_back({v, eid}); g[v].push_back({u, eid}); ++eid;
    };
    addEdge(0,1); addEdge(1,2); addEdge(2,0);
    addEdge(2,3); addEdge(3,4);

    BridgeFinder bf(n);
    bf.find(g);
    std::cout << "Мосты:\n";
    for (auto [u, v] : bf.bridges)
        std::cout << "  " << u << " -- " << v << "\n";

    std::cout << "\n=== Беллман-Форд ===\n";
    // Граф с отрицательными весами
    std::vector<Edge> edges = {
        {0,1,4},{0,2,5},{1,2,-3},{1,3,6},{2,3,1},{3,4,3}
    };
    bool negCycle;
    auto dist = bellmanFord(5, 0, edges, negCycle);
    std::cout << "Расстояния от 0:\n";
    for (int i = 0; i < 5; ++i)
        std::cout << "  0->" << i << " = " << (dist[i]==INT_MAX ? -1 : dist[i]) << "\n";
    std::cout << "Отрицательный цикл: " << (negCycle ? "да" : "нет") << "\n";

    // Тест с отрицательным циклом
    std::vector<Edge> negEdges = {{0,1,1},{1,2,1},{2,0,-3}};
    auto d2 = bellmanFord(3, 0, negEdges, negCycle);
    std::cout << "\nОтрицательный цикл 0->1->2->0(-3): " << (negCycle ? "да" : "нет") << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 05_bridges_bellman_ford.cpp -o bridges