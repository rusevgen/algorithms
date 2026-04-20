// ============================================================
//  Графы: BFS (Поиск в ширину)
// ============================================================
//  Сложность: O(V + E)
//  Применение:
//    - Кратчайший путь в невзвешенном графе
//    - Двудольность (bipartite check)
//    - Уровни обхода
//    - 0-1 BFS (ребра с весом 0 или 1)
// ============================================================

#include <iostream>
#include <vector>
#include <queue>
#include <deque>
#include <climits>

using Graph = std::vector<std::vector<int>>;

// ── 1. BFS: кратчайшие расстояния от source ──────────────────
std::vector<int> bfsDistance(const Graph& g, int src) {
    int n = g.size();
    std::vector<int> dist(n, -1);
    std::queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : g[v]) {
            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q.push(u);
            }
        }
    }
    return dist;
}

// ── 2. Восстановление кратчайшего пути ───────────────────────
std::vector<int> shortestPath(const Graph& g, int src, int dst) {
    int n = g.size();
    std::vector<int> prev(n, -1);
    std::vector<bool> visited(n, false);
    std::queue<int> q;
    visited[src] = true;
    q.push(src);
    while (!q.empty() && !visited[dst]) {
        int v = q.front(); q.pop();
        for (int u : g[v]) {
            if (!visited[u]) {
                visited[u] = true;
                prev[u] = v;
                q.push(u);
            }
        }
    }
    std::vector<int> path;
    for (int v = dst; v != -1; v = prev[v])
        path.push_back(v);
    std::reverse(path.begin(), path.end());
    if (path[0] != src) return {};  // нет пути
    return path;
}

// ── 3. Проверка двудольности ──────────────────────────────────
bool isBipartite(const Graph& g) {
    int n = g.size();
    std::vector<int> color(n, -1);
    for (int start = 0; start < n; ++start) {
        if (color[start] != -1) continue;
        std::queue<int> q;
        color[start] = 0;
        q.push(start);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int u : g[v]) {
                if (color[u] == -1) { color[u] = 1 - color[v]; q.push(u); }
                else if (color[u] == color[v]) return false;
            }
        }
    }
    return true;
}

// ── 4. 0-1 BFS (deque, O(V+E)) ───────────────────────────────
// Граф с рёбрами веса 0 или 1
using WGraph = std::vector<std::vector<std::pair<int,int>>>;

std::vector<int> bfs01(const WGraph& g, int src) {
    int n = g.size();
    std::vector<int> dist(n, INT_MAX);
    std::deque<int> dq;
    dist[src] = 0;
    dq.push_back(src);
    while (!dq.empty()) {
        int v = dq.front(); dq.pop_front();
        for (auto [u, w] : g[v]) {
            if (dist[v] + w < dist[u]) {
                dist[u] = dist[v] + w;
                if (w == 0) dq.push_front(u);
                else        dq.push_back(u);
            }
        }
    }
    return dist;
}

void print(const std::vector<int>& v) {
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

int main() {
    int n = 6;
    Graph g(n);
    auto addEdge = [&](int u, int v) { g[u].push_back(v); g[v].push_back(u); };
    addEdge(0,1); addEdge(0,2); addEdge(1,3); addEdge(2,4); addEdge(3,5); addEdge(4,5);

    std::cout << "=== Расстояния от вершины 0 ===\n";
    print(bfsDistance(g, 0));

    std::cout << "\n=== Кратчайший путь 0 -> 5 ===\n";
    print(shortestPath(g, 0, 5));

    std::cout << "\n=== Двудольность ===\n";
    std::cout << "Граф " << (isBipartite(g) ? "двудольный" : "не двудольный") << "\n";

    // Граф с нечётным циклом — не двудольный
    Graph odd(3);
    odd[0].push_back(1); odd[1].push_back(0);
    odd[1].push_back(2); odd[2].push_back(1);
    odd[2].push_back(0); odd[0].push_back(2);
    std::cout << "Треугольник " << (isBipartite(odd) ? "двудольный" : "не двудольный") << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 02_bfs.cpp -o bfs