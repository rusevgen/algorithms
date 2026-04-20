// ============================================================
//  Структуры данных: Двоичное дерево поиска (BST)
// ============================================================
//  Сложность (среднее): O(log n) для insert/search/delete
//  Сложность (худшее):  O(n) если дерево вырождается в список
//  Применение: упорядоченные словари, set/map «вручную»
// ============================================================

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

struct Node {
    int val;
    Node *left, *right;
    explicit Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

class BST {
    Node* root = nullptr;

    Node* insert(Node* node, int val) {
        if (!node) return new Node(val);
        if (val < node->val)  node->left  = insert(node->left,  val);
        else if (val > node->val) node->right = insert(node->right, val);
        return node;
    }

    Node* findMin(Node* node) {
        while (node->left) node = node->left;
        return node;
    }

    Node* remove(Node* node, int val) {
        if (!node) return nullptr;
        if      (val < node->val) node->left  = remove(node->left,  val);
        else if (val > node->val) node->right = remove(node->right, val);
        else {
            if (!node->left)  { auto* r = node->right; delete node; return r; }
            if (!node->right) { auto* l = node->left;  delete node; return l; }
            // 2 потомка: заменяем минимумом правого поддерева
            Node* succ = findMin(node->right);
            node->val  = succ->val;
            node->right = remove(node->right, succ->val);
        }
        return node;
    }

    bool search(Node* node, int val) const {
        if (!node) return false;
        if (val == node->val) return true;
        return val < node->val ? search(node->left, val) : search(node->right, val);
    }

    void inorder(Node* node, std::vector<int>& out) const {
        if (!node) return;
        inorder(node->left, out);
        out.push_back(node->val);
        inorder(node->right, out);
    }

    int height(Node* node) const {
        if (!node) return 0;
        return 1 + std::max(height(node->left), height(node->right));
    }

    void printLevel(Node* root) const {
        if (!root) return;
        std::queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            int sz = q.size();
            while (sz--) {
                Node* v = q.front(); q.pop();
                std::cout << v->val << " ";
                if (v->left)  q.push(v->left);
                if (v->right) q.push(v->right);
            }
            std::cout << "\n";
        }
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left); destroy(node->right); delete node;
    }

public:
    ~BST() { destroy(root); }

    void insert(int val) { root = insert(root, val); }
    void remove(int val) { root = remove(root, val); }
    bool search(int val) const { return search(root, val); }
    int  height()        const { return height(root); }

    std::vector<int> sorted() const {
        std::vector<int> out;
        inorder(root, out);
        return out;
    }

    void printByLevels() const { printLevel(root); }
};

int main() {
    BST tree;
    for (int v : {5, 3, 7, 1, 4, 6, 8, 2})
        tree.insert(v);

    std::cout << "=== По уровням ===\n";
    tree.printByLevels();

    std::cout << "\n=== Inorder (отсортировано) ===\n";
    for (int x : tree.sorted()) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\nВысота: " << tree.height() << "\n";
    std::cout << "Поиск 4: " << tree.search(4) << "\n";
    std::cout << "Поиск 9: " << tree.search(9) << "\n";

    tree.remove(3);
    std::cout << "\nПосле удаления 3: ";
    for (int x : tree.sorted()) std::cout << x << " ";
    std::cout << "\n";

    return 0;
}
// Компиляция: g++ -std=c++17 03_bst.cpp -o bst