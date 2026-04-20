// ============================================================
//  Структуры данных: Префиксное дерево (Trie)
// ============================================================
//  Сложность:
//    insert/search: O(L), L — длина слова
//    Память: O(ALPHABET_SIZE * L * N)
//  Применение:
//    - Автодополнение
//    - Словарь / спеллчекер
//    - XOR задачи (бинарный Trie)
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

// ── 1. Стандартный Trie ───────────────────────────────────────
class Trie {
    struct Node {
        std::unordered_map<char, std::unique_ptr<Node>> children;
        bool isEnd = false;
        int count = 0;   // количество слов с этим префиксом
    };

    std::unique_ptr<Node> root = std::make_unique<Node>();

    Node* traverse(const std::string& word, bool insert) {
        Node* cur = root.get();
        for (char c : word) {
            if (!cur->children.count(c)) {
                if (!insert) return nullptr;
                cur->children[c] = std::make_unique<Node>();
            }
            cur = cur->children[c].get();
            if (insert) cur->count++;
        }
        return cur;
    }

public:
    void insert(const std::string& word) {
        Node* node = traverse(word, true);
        node->isEnd = true;
    }

    bool search(const std::string& word) const {
        Node* node = const_cast<Trie*>(this)->traverse(word, false);
        return node && node->isEnd;
    }

    bool startsWith(const std::string& prefix) const {
        return const_cast<Trie*>(this)->traverse(prefix, false) != nullptr;
    }

    int countPrefix(const std::string& prefix) const {
        Node* node = const_cast<Trie*>(this)->traverse(prefix, false);
        return node ? node->count : 0;
    }

    // Автодополнение: все слова с данным префиксом
    void dfs(Node* node, std::string& current, std::vector<std::string>& results) {
        if (node->isEnd) results.push_back(current);
        for (auto& [c, child] : node->children) {
            current.push_back(c);
            dfs(child.get(), current, results);
            current.pop_back();
        }
    }

    std::vector<std::string> autocomplete(const std::string& prefix) {
        Node* node = traverse(prefix, false);
        std::vector<std::string> results;
        if (!node) return results;
        std::string cur = prefix;
        dfs(node, cur, results);
        return results;
    }
};

// ── 2. Бинарный Trie (XOR максимум) ──────────────────────────
class BinaryTrie {
    struct Node { int ch[2] = {-1,-1}; };
    std::vector<Node> nodes = {{}};

    void insert(int x) {
        int cur = 0;
        for (int i = 30; i >= 0; --i) {
            int bit = (x >> i) & 1;
            if (nodes[cur].ch[bit] == -1) {
                nodes[cur].ch[bit] = nodes.size();
                nodes.emplace_back();
            }
            cur = nodes[cur].ch[bit];
        }
    }

    int maxXor(int x) const {
        int cur = 0, result = 0;
        for (int i = 30; i >= 0; --i) {
            int bit = (x >> i) & 1;
            int want = 1 - bit;   // хотим противоположный бит для максимума
            if (nodes[cur].ch[want] != -1) { result |= (1 << i); cur = nodes[cur].ch[want]; }
            else                             cur = nodes[cur].ch[bit];
        }
        return result;
    }

public:
    // Максимальный XOR пары в массиве
    int maxPairXor(const std::vector<int>& a) {
        int maxVal = 0;
        for (int x : a) {
            insert(x);
            maxVal = std::max(maxVal, maxXor(x));
        }
        return maxVal;
    }
};

int main() {
    std::cout << "=== Trie ===\n";
    Trie trie;
    for (const std::string& w : {"apple", "app", "application", "apt", "apply", "banana", "band"})
        trie.insert(w);

    std::cout << "search(app):         " << trie.search("app") << "\n";
    std::cout << "search(appl):        " << trie.search("appl") << "\n";
    std::cout << "startsWith(app):     " << trie.startsWith("app") << "\n";
    std::cout << "countPrefix(app):    " << trie.countPrefix("app") << "\n";

    std::cout << "\nАвтодополнение 'app':\n";
    for (const auto& w : trie.autocomplete("app"))
        std::cout << "  " << w << "\n";

    std::cout << "\n=== Бинарный Trie — макс. XOR ===\n";
    BinaryTrie bt;
    std::vector<int> nums = {3, 10, 5, 25, 2, 8};
    std::cout << "Массив: 3 10 5 25 2 8\n";
    std::cout << "Макс. XOR пары: " << bt.maxPairXor(nums) << "\n";  // 28 = 5 XOR 25

    return 0;
}
// Компиляция: g++ -std=c++17 07_trie.cpp -o trie