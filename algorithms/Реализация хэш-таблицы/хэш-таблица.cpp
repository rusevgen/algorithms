// ============================================================
//  Структуры данных: Хеш-таблица (собственная реализация)
// ============================================================
//  Разрешение коллизий:
//    1. Метод цепочек (Chaining)
//    2. Открытая адресация (Open Addressing, linear probing)
//  Сложность: O(1) среднее для insert/search/delete
// ============================================================

#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <optional>
#include <functional>

// ── 1. Хеш-таблица методом цепочек ───────────────────────────
template<typename K, typename V>
class ChainHashMap {
    struct Entry { K key; V value; };
    std::vector<std::list<Entry>> buckets;
    int sz = 0, capacity;

    int hash(const K& key) const {
        return std::hash<K>{}(key) % capacity;
    }

public:
    explicit ChainHashMap(int cap = 16) : buckets(cap), capacity(cap) {}

    void put(const K& key, const V& value) {
        int h = hash(key);
        for (auto& e : buckets[h]) {
            if (e.key == key) { e.value = value; return; }
        }
        buckets[h].push_back({key, value});
        ++sz;
        if (sz > capacity * 0.75) rehash();   // load factor
    }

    std::optional<V> get(const K& key) const {
        int h = hash(key);
        for (const auto& e : buckets[h])
            if (e.key == key) return e.value;
        return std::nullopt;
    }

    bool remove(const K& key) {
        int h = hash(key);
        auto& bucket = buckets[h];
        for (auto it = bucket.begin(); it != bucket.end(); ++it)
            if (it->key == key) { bucket.erase(it); --sz; return true; }
        return false;
    }

    void rehash() {
        capacity *= 2;
        std::vector<std::list<Entry>> newBuckets(capacity);
        for (auto& bucket : buckets)
            for (auto& e : bucket)
                newBuckets[std::hash<K>{}(e.key) % capacity].push_back(e);
        buckets = std::move(newBuckets);
    }

    int size() const { return sz; }

    double loadFactor() const { return (double)sz / capacity; }

    void print() const {
        for (int i = 0; i < capacity; ++i) {
            if (buckets[i].empty()) continue;
            std::cout << "[" << i << "]: ";
            for (const auto& e : buckets[i])
                std::cout << "{" << e.key << ":" << e.value << "} ";
            std::cout << "\n";
        }
    }
};

// ── 2. Полиномиальное хеширование строк ───────────────────────
struct StringHash {
    static const long long BASE = 31, MOD = 1e9 + 7;
    std::vector<long long> h, pw;

    StringHash(const std::string& s) : h(s.size()+1, 0), pw(s.size()+1, 1) {
        for (int i = 0; i < (int)s.size(); ++i) {
            h[i+1] = (h[i] * BASE + (s[i]-'a'+1)) % MOD;
            pw[i+1] = pw[i] * BASE % MOD;
        }
    }

    // Хеш подстроки s[l..r]
    long long get(int l, int r) const {
        return (h[r+1] - h[l] * pw[r-l+1] % MOD + MOD) % MOD;
    }
};

int main() {
    std::cout << "=== Хеш-таблица (цепочки) ===\n";
    ChainHashMap<std::string, int> map;
    map.put("apple",  5);
    map.put("banana", 3);
    map.put("cherry", 7);
    map.put("date",   2);
    map.put("apple",  10);    // обновление

    std::cout << "apple:  " << map.get("apple").value_or(-1) << "\n";
    std::cout << "banana: " << map.get("banana").value_or(-1) << "\n";
    std::cout << "mango:  " << map.get("mango").value_or(-1) << "\n";
    map.remove("banana");
    std::cout << "После удаления banana: " << map.get("banana").value_or(-1) << "\n";
    std::cout << "Размер: " << map.size() << ", load: " << map.loadFactor() << "\n";

    std::cout << "\n=== Хеш подстрок ===\n";
    std::string s = "abcabc";
    StringHash sh(s);
    std::cout << "hash[0..2] == hash[3..5]: "
              << (sh.get(0,2) == sh.get(3,5) ? "да" : "нет") << "\n";
    std::cout << "hash[0..2] == hash[0..1]: "
              << (sh.get(0,2) == sh.get(0,1) ? "да" : "нет") << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 06_hash_table.cpp -o hashtable