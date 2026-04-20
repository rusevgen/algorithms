// ============================================================
//  Динамическое программирование: Монеты и Интервальное ДП
// ============================================================
//  Задачи:
//    1. Размен монет (Coin Change) — минимум монет / количество способов
//    2. Оптимальное умножение матриц (Matrix Chain Multiplication)
//    3. Палиндромное разбиение
// ============================================================

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

// ── 1. Монеты: минимальное количество ─────────────────────────
int coinChangeMin(const std::vector<int>& coins, int amount) {
    std::vector<int> dp(amount+1, INT_MAX);
    dp[0] = 0;
    for (int a = 1; a <= amount; ++a)
        for (int c : coins)
            if (c <= a && dp[a-c] != INT_MAX)
                dp[a] = std::min(dp[a], dp[a-c] + 1);
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

// ── 2. Монеты: количество способов ────────────────────────────
long long coinChangeWays(const std::vector<int>& coins, int amount) {
    std::vector<long long> dp(amount+1, 0);
    dp[0] = 1;
    for (int c : coins)          // порядок важен: монеты снаружи = комбинации
        for (int a = c; a <= amount; ++a)
            dp[a] += dp[a-c];
    return dp[amount];
}

// ── 3. Умножение матриц (Matrix Chain) ────────────────────────
// dims[i] × dims[i+1] — размер матрицы i
// dp[i][j] = минимум операций для произведения матриц i..j
int matrixChain(const std::vector<int>& dims) {
    int n = dims.size() - 1;     // количество матриц
    std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));

    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i <= n-len; ++i) {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; ++k) {
                int cost = dp[i][k] + dp[k+1][j] + dims[i]*dims[k+1]*dims[j+1];
                dp[i][j] = std::min(dp[i][j], cost);
            }
        }
    }
    return dp[0][n-1];
}

// ── 4. Минимальное количество разрезов палиндрома ─────────────
int palindromePartition(const std::string& s) {
    int n = s.size();
    // isPalin[i][j] — является ли s[i..j] палиндромом
    std::vector<std::vector<bool>> isPalin(n, std::vector<bool>(n, false));
    for (int i = 0; i < n; ++i) isPalin[i][i] = true;
    for (int len = 2; len <= n; ++len)
        for (int i = 0; i <= n-len; ++i) {
            int j = i+len-1;
            isPalin[i][j] = (s[i] == s[j]) && (len == 2 || isPalin[i+1][j-1]);
        }

    std::vector<int> dp(n, INT_MAX);
    for (int i = 0; i < n; ++i) {
        if (isPalin[0][i]) { dp[i] = 0; continue; }
        for (int j = 1; j <= i; ++j)
            if (isPalin[j][i] && dp[j-1] != INT_MAX)
                dp[i] = std::min(dp[i], dp[j-1] + 1);
    }
    return dp[n-1];
}

int main() {
    std::cout << "=== Монеты: минимум ===\n";
    std::vector<int> coins = {1, 5, 10, 25};
    for (int a : {11, 30, 100})
        std::cout << "amount=" << a << " -> " << coinChangeMin(coins, a) << " монет\n";

    std::cout << "\n=== Монеты: способов ===\n";
    std::cout << "способов для 10: " << coinChangeWays({1,2,5}, 10) << "\n";   // 10

    std::cout << "\n=== Matrix Chain ===\n";
    // Матрицы: 40×20, 20×30, 30×10, 10×30
    std::vector<int> dims = {40, 20, 30, 10, 30};
    std::cout << "Мин. операций: " << matrixChain(dims) << "\n";  // 26000

    std::cout << "\n=== Разрезы палиндрома ===\n";
    for (const std::string& s : {"aab", "aaabba", "abcde"})
        std::cout << '"' << s << "\": " << palindromePartition(s) << " разрез(а)\n";

    return 0;
}
// Компиляция: g++ -std=c++17 03_coin_change_interval_dp.cpp -o dp_coins