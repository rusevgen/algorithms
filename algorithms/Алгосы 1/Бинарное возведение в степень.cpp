// ============================================================
//  Бинарное возведение в степень + Матрица в степень
// ============================================================
//  Сложность:
//    binpow:    O(log n)
//    matpow:    O(k³ log n)  — k×k матрица
//  Применение:
//    - Быстрое возведение по модулю
//    - Числа Фибоначчи за O(log n)
//    - Линейные рекуррентные соотношения
// ============================================================

#include <iostream>
#include <vector>

using ll  = long long;
using Mat = std::vector<std::vector<ll>>;

const ll MOD = 1e9 + 7;

// ── 1. Бинарное возведение числа в степень ────────────────────
ll binpow(ll base, ll exp, ll mod = MOD) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// ── 2. Матричное умножение ────────────────────────────────────
Mat matmul(const Mat& A, const Mat& B, ll mod = MOD) {
    int n = A.size();
    Mat C(n, std::vector<ll>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k)
            if (A[i][k])
                for (int j = 0; j < n; ++j)
                    C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % mod;
    return C;
}

// ── 3. Матрица в степень ──────────────────────────────────────
Mat matpow(Mat M, ll p, ll mod = MOD) {
    int n = M.size();
    Mat result(n, std::vector<ll>(n, 0));
    for (int i = 0; i < n; ++i) result[i][i] = 1;  // единичная матрица
    while (p > 0) {
        if (p & 1) result = matmul(result, M, mod);
        M = matmul(M, M, mod);
        p >>= 1;
    }
    return result;
}

// ── 4. Числа Фибоначчи через матрицу ─────────────────────────
// [F(n+1)]   [1 1]^n   [F(1)]
// [F(n)  ] = [1 0]   * [F(0)]
ll fibonacci(ll n, ll mod = MOD) {
    if (n <= 1) return n;
    Mat M = {{1, 1}, {1, 0}};
    Mat R = matpow(M, n-1, mod);
    return R[0][0];
}

int main() {
    std::cout << "=== Бинарное возведение ===\n";
    std::cout << "2^10     = " << binpow(2, 10) << "\n";        // 1024
    std::cout << "3^1000000 mod 10^9+7 = " << binpow(3, 1e6) << "\n";

    std::cout << "\n=== Числа Фибоначчи (матрица) ===\n";
    for (ll i : {1, 5, 10, 50, 100})
        std::cout << "F(" << i << ") = " << fibonacci(i) << "\n";

    std::cout << "\n=== Проверка матричного возведения ===\n";
    Mat M = {{2, 1}, {1, 1}};
    auto R = matpow(M, 4);
    // M^4 должно быть [[34,21],[21,13]] (матрица Фибоначчи)
    std::cout << "M^4 = [[" << R[0][0] << "," << R[0][1]
              << "],[" << R[1][0] << "," << R[1][1] << "]]\n";

    return 0;
}
// Компиляция: g++ -std=c++17 02_binary_matrix_pow.cpp -o matpow