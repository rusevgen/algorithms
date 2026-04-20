// ============================================================
//  Графы: Алгоритм Дейкстры
// ============================================================
//  Сложность: O((V + E) log V) с priority_queue
//  Ограничение: нет рёбер с отрицательным весом!
//  Применение: кратчайший путь в взвешенном графе
// ============================================================

#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using ll = long long;
using pii = std::pair<ll, int>;   // (расстояние, вершина)
using WGraph = std::vector<std::vector<std::pair<int,ll>>>;

// ── Дейкстра ─────────────────────────────────────────────────
std::pair<std::vector<ll>, std::vector<int>>
dijkstra(const WGraph& g, int src) {
    int n = g.size();
    std::vector<ll>  dist(n, LLONG_MAX);
    std::vector<int> prev(n, -1);
    std::priority_queue<pii, std::vector<pii>, std::greater<>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (d > dist[v]) continue;   // устаревший элемент

        for (auto [u, w] : g[v]) {
            if (dist[v] + w < dist[u]) {
                dist[u] = dist[v] + w;
                prev[u] = v;
                pq.push({dist[u], u});
            }
        }
    }
    return {dist, prev};
}

std::vector<int> getPath(const std::vector<int>& prev, int dst) {
    std::vector<int> path;
    for (int v = dst; v != -1; v = prev[v])
        path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}

int main() {
    //    (2)      (1)
    // 0 ──── 1 ──── 3
    // |      |      |
    // (4)   (3)   (2)
    // |      |      |
    // 2 ──── 4 ──── 5
    //    (1)      (5)
    int n = 6;
    WGraph g(n);
    auto addEdge = [&](int u, int v, ll w) {
        g[u].push_back({v, w}); g[v].push_back({u, w});
    };
    addEdge(0,1,2); addEdge(0,2,4);
    addEdge(1,3,1); addEdge(1,4,3);
    addEdge(2,4,1); addEdge(3,5,2);
    addEdge(4,5,5);

    auto [dist, prev] = dijkstra(g, 0);

    std::cout << "Расстояния от вершины 0:\n";
    for (int i = 0; i < n; ++i)
        std::cout << "  0 -> " << i << " = " << dist[i] << "\n";

    std::cout << "\nКратчайший путь 0 -> 5: ";
    for (int v : getPath(prev, 5)) std::cout << v << " ";
    std::cout << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 03_dijkstra.cpp -o dijkstra