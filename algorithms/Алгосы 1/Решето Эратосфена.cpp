// ============================================================
//  Решето Эратосфена + Линейное решето
// ============================================================
//  Сложность:
//    Классическое: O(n log log n) время, O(n) память
//    Линейное:     O(n) время, O(n) память
//  Применение: простые числа, факторизация, функции Эйлера
// ============================================================

#include <iostream>
#include <vector>
#include <cmath>

// ── 1. Классическое решето ────────────────────────────────────
std::vector<int> sieveClassic(int n) {
    std::vector<bool> isPrime(n+1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; (long long)i*i <= n; ++i)
        if (isPrime[i])
            for (int j = i*i; j <= n; j += i)
                isPrime[j] = false;
    std::vector<int> primes;
    for (int i = 2; i <= n; ++i)
        if (isPrime[i]) primes.push_back(i);
    return primes;
}

// ── 2. Линейное решето (каждое число вычёркивается 1 раз) ─────
std::vector<int> sieveLinear(int n) {
    std::vector<int> smallest(n+1, 0);  // наименьший простой делитель
    std::vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (!smallest[i]) {
            smallest[i] = i;
            primes.push_back(i);
        }
        for (int j = 0; j < (int)primes.size() && primes[j] <= smallest[i] && (long long)i*primes[j] <= n; ++j)
            smallest[i * primes[j]] = primes[j];
    }
    return primes;
}

// ── 3. Факторизация через решето ──────────────────────────────
std::vector<int> sieveSpf(int n) {     // spf = smallest prime factor
    std::vector<int> spf(n+1);
    for (int i = 0; i <= n; ++i) spf[i] = i;
    for (int i = 2; (long long)i*i <= n; ++i)
        if (spf[i] == i)               // i — простое
            for (int j = i*i; j <= n; j += i)
                if (spf[j] == j) spf[j] = i;
    return spf;
}

std::vector<int> factorize(int n, const std::vector<int>& spf) {
    std::vector<int> factors;
    while (n > 1) {
        factors.push_back(spf[n]);
        n /= spf[n];
    }
    return factors;
}

int main() {
    const int N = 50;
    auto p1 = sieveClassic(N);
    std::cout << "Простые до " << N << " (классическое):\n";
    for (int p : p1) std::cout << p << " ";
    std::cout << "\nВсего: " << p1.size() << "\n\n";

    auto spf = sieveSpf(1000);
    for (int x : {12, 360, 999, 97}) {
        std::cout << "Факторизация " << x << ": ";
        for (int f : factorize(x, spf)) std::cout << f << " ";
        std::cout << "\n";
    }

    return 0;
}
// Компиляция: g++ -std=c++17 01_sieve.cpp -o sieve