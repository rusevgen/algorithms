// ============================================================
//  Динамическое программирование: Рюкзак и НОП
// ============================================================
//  Задачи:
//    1. Задача о рюкзаке 0/1
//    2. Рюкзак с неограниченным количеством
//    3. Наибольшая общая подпоследовательность (НОП / LCS)
// ============================================================

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// ── 1. Рюкзак 0/1 ─────────────────────────────────────────────
// Предметы: массивы weight[] и value[]. Вместимость W.
// dp[i][w] = макс. ценность первых i предметов при вместимости w
int knapsack01(const std::vector<int>& weight, const std::vector<int>& value, int W) {
    int n = weight.size();
    std::vector<std::vector<int>> dp(n+1, std::vector<int>(W+1, 0));

    for (int i = 1; i <= n; ++i)
        for (int w = 0; w <= W; ++w) {
            dp[i][w] = dp[i-1][w];   // не берём предмет i
            if (weight[i-1] <= w)
                dp[i][w] = std::max(dp[i][w], dp[i-1][w - weight[i-1]] + value[i-1]);
        }

    // Восстановление набора
    std::cout << "Взяты предметы: ";
    int w = W;
    for (int i = n; i >= 1; --i) {
        if (dp[i][w] != dp[i-1][w]) {
            std::cout << i << " ";
            w -= weight[i-1];
        }
    }
    std::cout << "\n";
    return dp[n][W];
}

// ── 2. Рюкзак с неограниченным количеством ────────────────────
// dp[w] = максимальная ценность при вместимости w
int knapsackUnbounded(const std::vector<int>& weight, const std::vector<int>& value, int W) {
    std::vector<int> dp(W+1, 0);
    for (int w = 1; w <= W; ++w)
        for (int i = 0; i < (int)weight.size(); ++i)
            if (weight[i] <= w)
                dp[w] = std::max(dp[w], dp[w - weight[i]] + value[i]);
    return dp[W];
}

// ── 3. НОП (LCS) ──────────────────────────────────────────────
std::string lcs(const std::string& s1, const std::string& s2) {
    int m = s1.size(), n = s2.size();
    std::vector<std::vector<int>> dp(m+1, std::vector<int>(n+1, 0));

    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
            dp[i][j] = (s1[i-1] == s2[j-1])
                       ? dp[i-1][j-1] + 1
                       : std::max(dp[i-1][j], dp[i][j-1]);

    // Восстановление строки
    std::string result;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (s1[i-1] == s2[j-1]) { result += s1[i-1]; --i; --j; }
        else if (dp[i-1][j] > dp[i][j-1]) --i;
        else --j;
    }
    std::reverse(result.begin(), result.end());
    return result;
}

int main() {
    std::cout << "=== Рюкзак 0/1 ===\n";
    std::vector<int> wt = {2, 3, 4, 5};
    std::vector<int> vl = {3, 4, 5, 6};
    int W = 8;
    std::cout << "Макс. ценность: " << knapsack01(wt, vl, W) << "\n";

    std::cout << "\n=== Рюкзак без ограничений ===\n";
    std::vector<int> wt2 = {1, 3, 4, 5};
    std::vector<int> vl2 = {1, 4, 5, 7};
    std::cout << "Макс. ценность (W=8): " << knapsackUnbounded(wt2, vl2, 8) << "\n";

    std::cout << "\n=== LCS ===\n";
    std::string a = "ABCBDAB", b = "BDCAB";
    std::string l = lcs(a, b);
    std::cout << "LCS(\"" << a << "\", \"" << b << "\") = \"" << l << "\"\n";
    std::cout << "Длина: " << l.size() << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 01_knapsack_lcs.cpp -o dp_knapsack