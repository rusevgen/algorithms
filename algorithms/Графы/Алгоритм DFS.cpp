// ============================================================
//  Графы: DFS (Поиск в глубину)
// ============================================================
//  Сложность: O(V + E)
//  Применение:
//    - Обход графа
//    - Поиск компонент связности
//    - Топологическая сортировка
//    - Поиск циклов
//    - Мосты и точки сочленения
// ============================================================

#include <iostream>
#include <vector>
#include <stack>

using Graph = std::vector<std::vector<int>>;

// ── 1. Рекурсивный DFS ────────────────────────────────────────
void dfsRecursive(const Graph& g, int v, std::vector<bool>& visited,
                  std::vector<int>& order) {
    visited[v] = true;
    order.push_back(v);
    for (int u : g[v])
        if (!visited[u])
            dfsRecursive(g, u, visited, order);
}

// ── 2. Итеративный DFS (через стек) ──────────────────────────
std::vector<int> dfsIterative(const Graph& g, int start) {
    int n = g.size();
    std::vector<bool> visited(n, false);
    std::vector<int> order;
    std::stack<int> st;
    st.push(start);
    while (!st.empty()) {
        int v = st.top(); st.pop();
        if (visited[v]) continue;
        visited[v] = true;
        order.push_back(v);
        // Добавляем в обратном порядке для совпадения с рекурсивным
        for (int i = g[v].size()-1; i >= 0; --i)
            if (!g[v][i] || !visited[g[v][i]])
                st.push(g[v][i]);
    }
    return order;
}

// ── 3. Топологическая сортировка (DFS) ───────────────────────
void topoSort(const Graph& g, int v, std::vector<bool>& visited,
              std::vector<int>& order) {
    visited[v] = true;
    for (int u : g[v])
        if (!visited[u])
            topoSort(g, u, visited, order);
    order.push_back(v);   // добавляем после обхода всех потомков
}

// ── 4. Подсчёт компонент связности ───────────────────────────
int countComponents(const Graph& g) {
    int n = g.size(), count = 0;
    std::vector<bool> visited(n, false);
    std::vector<int> dummy;
    for (int i = 0; i < n; ++i)
        if (!visited[i]) { dfsRecursive(g, i, visited, dummy); ++count; }
    return count;
}

void print(const std::vector<int>& v) {
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

int main() {
    // Граф из 7 вершин
    //  0 -- 1 -- 3
    //  |    |
    //  2    4 -- 5
    //             |
    //             6
    int n = 7;
    Graph g(n);
    auto addEdge = [&](int u, int v) { g[u].push_back(v); g[v].push_back(u); };
    addEdge(0,1); addEdge(0,2); addEdge(1,3); addEdge(1,4); addEdge(4,5); addEdge(5,6);

    std::cout << "=== DFS рекурсивный с вершины 0 ===\n";
    std::vector<bool> vis(n, false);
    std::vector<int> order;
    dfsRecursive(g, 0, vis, order);
    print(order);

    std::cout << "=== DFS итеративный с вершины 0 ===\n";
    print(dfsIterative(g, 0));

    // Топо-сортировка (на DAG)
    std::cout << "\n=== Топологическая сортировка ===\n";
    // 5 -> 0 -> 4 -> 2 -> 3 -> 1
    Graph dag(6);
    dag[5].push_back(0); dag[5].push_back(2);
    dag[4].push_back(0); dag[4].push_back(1);
    dag[2].push_back(3); dag[3].push_back(1);
    std::vector<bool> vis2(6, false);
    std::vector<int> topo;
    for (int i = 5; i >= 0; --i)
        if (!vis2[i]) topoSort(dag, i, vis2, topo);
    std::reverse(topo.begin(), topo.end());
    print(topo);

    return 0;
}

// проверка на связность и ацикличность
#include <iostream>
#include <vector>
#include <stack>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<vector<int>> v(n + 1);
    for (int i = 0; i < k; ++i) {
        int a, b;
        cin >> a >> b;
        v[a].push_back(b);
        v[b].push_back(a);
    }
    vector<bool> visited(n + 1, false);
    std::vector<pair<int, int>> st;
    st.reserve(n);
    st.push_back({1, -1});
    visited[1] = true;
    int c = 1;
    bool f = false;

    while (!st.empty() && !f) {
        auto [u, p] = st.back();
        st.pop_back();
        for (int i : v[u]) {
            if (i == p) {
                continue;
            }
            if (visited[i]) {
                f = true;
                break;
            }
            visited[i] = true;
            ++c;
            st.push_back({i, u});
        }
    }
    if (!f && c == n) {
        cout << "YES";
    } else {cout << "NO";}
}
