// ============================================================
//  Динамическое программирование: НВП и Расстояние Левенштейна
// ============================================================
//  Задачи:
//    1. Наибольшая возрастающая подпоследовательность (LIS)
//       — O(n²) DP и O(n log n) через бинпоиск
//    2. Редакционное расстояние (Edit Distance / Levenshtein)
// ============================================================

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// ── 1. НВП — O(n²) с восстановлением ─────────────────────────
std::vector<int> lisDP(const std::vector<int>& a) {
    int n = a.size();
    std::vector<int> dp(n, 1), prev(n, -1);
    int maxLen = 1, maxIdx = 0;

    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (a[j] < a[i] && dp[j]+1 > dp[i]) {
                dp[i] = dp[j]+1;
                prev[i] = j;
            }
        }
        if (dp[i] > maxLen) { maxLen = dp[i]; maxIdx = i; }
    }

    std::vector<int> lis;
    for (int i = maxIdx; i != -1; i = prev[i])
        lis.push_back(a[i]);
    std::reverse(lis.begin(), lis.end());
    return lis;
}

// ── 2. НВП — O(n log n) через бинарный поиск ─────────────────
int lisNlogN(const std::vector<int>& a) {
    std::vector<int> tails;  // tails[i] = минимальный хвост НВП длины i+1
    for (int x : a) {
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else                   *it = x;
    }
    return tails.size();
}

// ── 3. Расстояние Левенштейна ─────────────────────────────────
// Минимальное кол-во операций (вставка, удаление, замена) для s1 → s2
int editDistance(const std::string& s1, const std::string& s2) {
    int m = s1.size(), n = s2.size();
    std::vector<std::vector<int>> dp(m+1, std::vector<int>(n+1));

    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;

    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j) {
            if (s1[i-1] == s2[j-1]) dp[i][j] = dp[i-1][j-1];
            else dp[i][j] = 1 + std::min({dp[i-1][j],    // удаление
                                          dp[i][j-1],    // вставка
                                          dp[i-1][j-1]}); // замена
        }
    return dp[m][n];
}

// ── 4. Восстановление операций ────────────────────────────────
void traceEditOps(const std::string& s1, const std::string& s2) {
    int m = s1.size(), n = s2.size();
    std::vector<std::vector<int>> dp(m+1, std::vector<int>(n+1));
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j) {
            if (s1[i-1] == s2[j-1]) dp[i][j] = dp[i-1][j-1];
            else dp[i][j] = 1 + std::min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
        }

    // Восстановление
    int i = m, j = n;
    std::vector<std::string> ops;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && s1[i-1] == s2[j-1]) { --i; --j; }
        else if (j > 0 && (i == 0 || dp[i][j-1] < dp[i-1][j] && dp[i][j-1] <= dp[i-1][j-1]))
            { ops.push_back("Вставить '" + std::string(1,s2[j-1]) + "'"); --j; }
        else if (i > 0 && (j == 0 || dp[i-1][j] < dp[i][j-1] && dp[i-1][j] <= dp[i-1][j-1]))
            { ops.push_back("Удалить '" + std::string(1,s1[i-1]) + "'"); --i; }
        else { ops.push_back("Заменить '" + std::string(1,s1[i-1]) + "' на '" + s2[j-1] + "'"); --i; --j; }
    }
    for (auto& op : ops) std::cout << "  " << op << "\n";
}

int main() {
    std::cout << "=== НВП O(n²) ===\n";
    std::vector<int> a = {10, 9, 2, 5, 3, 7, 101, 18};
    auto lis = lisDP(a);
    std::cout << "НВП: ";
    for (int x : lis) std::cout << x << " ";
    std::cout << "\nДлина: " << lis.size() << "\n";

    std::cout << "\n=== НВП O(n log n) ===\n";
    std::cout << "Длина: " << lisNlogN(a) << "\n";

    std::cout << "\n=== Расстояние Левенштейна ===\n";
    auto show = [](const std::string& a, const std::string& b) {
        std::cout << '"' << a << "\" -> \"" << b << "\": " << editDistance(a,b) << "\n";
    };
    show("kitten", "sitting");
    show("sunday", "saturday");

    std::cout << "\n=== Операции: kitten -> sitting ===\n";
    traceEditOps("kitten", "sitting");

    return 0;
}
// Компиляция: g++ -std=c++17 02_lis_edit_distance.cpp -o lis_edit