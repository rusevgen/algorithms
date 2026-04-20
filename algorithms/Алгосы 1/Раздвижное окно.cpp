// ============================================================
//  Скользящее окно (Sliding Window)
// ============================================================
//  Сложность: O(n) вместо наивного O(n*k)
//  Применение:
//    - Максимум/минимум подмассива фиксированной длины
//    - Наибольшая подстрока без повторений
//    - Подмассив с суммой равной X
// ============================================================

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <deque>
#include <climits>

// ── 1. Максимум в каждом окне размера k (deque, O(n)) ────────
std::vector<int> maxSlidingWindow(const std::vector<int>& a, int k) {
    std::deque<int> dq;   // хранит индексы
    std::vector<int> res;
    for (int i = 0; i < (int)a.size(); ++i) {
        // убрать элементы вне окна
        while (!dq.empty() && dq.front() < i - k + 1) dq.pop_front();
        // убрать элементы меньше текущего
        while (!dq.empty() && a[dq.back()] < a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

// ── 2. Наибольшая подстрока без повторений ────────────────────
int longestUniqueSubstring(const std::string& s) {
    std::unordered_map<char, int> last;
    int maxLen = 0, l = 0;
    for (int r = 0; r < (int)s.size(); ++r) {
        if (last.count(s[r]) && last[s[r]] >= l)
            l = last[s[r]] + 1;
        last[s[r]] = r;
        maxLen = std::max(maxLen, r - l + 1);
    }
    return maxLen;
}

// ── 3. Подстрока с не более k разными символами ───────────────
int longestSubstringKDistinct(const std::string& s, int k) {
    std::unordered_map<char, int> freq;
    int maxLen = 0, l = 0;
    for (int r = 0; r < (int)s.size(); ++r) {
        freq[s[r]]++;
        while ((int)freq.size() > k) {
            if (--freq[s[l]] == 0) freq.erase(s[l]);
            ++l;
        }
        maxLen = std::max(maxLen, r - l + 1);
    }
    return maxLen;
}

int main() {
    std::cout << "=== Максимум в скользящем окне ===\n";
    std::vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    auto res = maxSlidingWindow(a, 3);
    std::cout << "k=3: ";
    for (int x : res) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\n=== Длиннейшая подстрока без повторений ===\n";
    for (const std::string& s : {"abcabcbb", "bbbbb", "pwwkew"})
        std::cout << '"' << s << "\" -> " << longestUniqueSubstring(s) << "\n";

    std::cout << "\n=== Подстрока с <= 2 разными символами ===\n";
    std::cout << "\"eceba\" k=2 -> " << longestSubstringKDistinct("eceba", 2) << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 02_sliding_window.cpp -o sliding