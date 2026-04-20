// ============================================================
//  Математика: Комбинаторика и Быстрое возведение
// ============================================================
//  Ключевые концепции:
//    - Факториалы по модулю
//    - Биномиальные коэффициенты (треугольник Паскаля)
//    - C(n,k) за O(k) через обратный элемент
//    - Числа Каталана
// ============================================================

#include <iostream>
#include <vector>

using ll = long long;
const ll MOD = 1e9 + 7;

ll binpow(ll base, ll exp, ll mod = MOD) {
    ll res = 1; base %= mod;
    for (; exp > 0; exp >>= 1) {
        if (exp & 1) res = res * base % mod;
        base = base * base % mod;
    }
    return res;
}

ll modInverse(ll a, ll mod = MOD) { return binpow(a, mod-2, mod); }

// ── Предпосчитанные факториалы ────────────────────────────────
struct Comb {
    int n;
    std::vector<ll> fact, inv_fact;

    Comb(int n) : n(n), fact(n+1), inv_fact(n+1) {
        fact[0] = 1;
        for (int i = 1; i <= n; ++i) fact[i] = fact[i-1] * i % MOD;
        inv_fact[n] = modInverse(fact[n]);
        for (int i = n-1; i >= 0; --i) inv_fact[i] = inv_fact[i+1] * (i+1) % MOD;
    }

    ll C(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return fact[n] % MOD * inv_fact[k] % MOD * inv_fact[n-k] % MOD;
    }

    ll P(int n, int k) const {   // Перестановки A(n,k)
        if (k < 0 || k > n) return 0;
        return fact[n] % MOD * inv_fact[n-k] % MOD;
    }
};

// ── Треугольник Паскаля (маленькие n) ─────────────────────────
void pascalTriangle(int rows) {
    std::vector<std::vector<ll>> pascal(rows, std::vector<ll>(rows, 0));
    for (int i = 0; i < rows; ++i) {
        pascal[i][0] = pascal[i][i] = 1;
        for (int j = 1; j < i; ++j)
            pascal[i][j] = pascal[i-1][j-1] + pascal[i-1][j];
    }
    std::cout << "Треугольник Паскаля:\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j <= i; ++j)
            std::cout << pascal[i][j] << " ";
        std::cout << "\n";
    }
}

// ── Числа Каталана ────────────────────────────────────────────
// C_n = C(2n,n) / (n+1) — количество правильных скобочных последовательностей
ll catalan(int n, const Comb& comb) {
    return comb.C(2*n, n) % MOD * modInverse(n+1) % MOD;
}

// ── Звёзды и перегородки ─────────────────────────────────────
// Количество способов разложить n одинаковых объектов по k ящикам
// = C(n + k - 1, k - 1)
ll starsAndBars(int n, int k, const Comb& comb) {
    return comb.C(n + k - 1, k - 1);
}

int main() {
    Comb comb(1000000);

    std::cout << "=== Биномиальные коэффициенты ===\n";
    for (int k = 0; k <= 5; ++k)
        std::cout << "C(10," << k << ") = " << comb.C(10, k) << "\n";

    std::cout << "\nC(1000000, 500000) mod 10^9+7 = " << comb.C(1000000, 500000) << "\n";

    std::cout << "\n=== Перестановки A(n,k) ===\n";
    std::cout << "A(5,2) = " << comb.P(5,2) << "\n";   // 20
    std::cout << "A(10,4) = " << comb.P(10,4) << "\n"; // 5040

    std::cout << "\n=== Числа Каталана ===\n";
    for (int n = 0; n <= 10; ++n)
        std::cout << "C_" << n << " = " << catalan(n, comb) << "\n";

    std::cout << "\n=== Звёзды и перегородки ===\n";
    // n=5 объектов, k=3 ящика
    std::cout << "Способов (n=5,k=3): " << starsAndBars(5, 3, comb) << "\n"; // C(7,2)=21

    pascalTriangle(8);
    return 0;
}
// Компиляция: g++ -std=c++17 04_combinatorics.cpp -o combinatorics