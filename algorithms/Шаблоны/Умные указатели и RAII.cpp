// ============================================================
//  Память: Умные указатели и RAII
// ============================================================
//  Ключевые концепции:
//    - unique_ptr: единственный владелец
//    - shared_ptr: совместное владение (счётчик ссылок)
//    - weak_ptr:   наблюдатель без владения
//    - RAII:       Resource Acquisition Is Initialization
// ============================================================

#include <iostream>
#include <memory>
#include <vector>
#include <string>

// ── Класс для наблюдения за созданием/удалением ──────────────
class Resource {
    std::string name;
public:
    explicit Resource(const std::string& n) : name(n) {
        std::cout << "[create] " << name << "\n";
    }
    ~Resource() { std::cout << "[destroy] " << name << "\n"; }
    void use() const { std::cout << "[use] " << name << "\n"; }
    const std::string& getName() const { return name; }
};

// ── RAII-обёртка для файлового дескриптора ───────────────────
class FileHandle {
    FILE* fp = nullptr;
public:
    explicit FileHandle(const char* path, const char* mode) {
        fp = fopen(path, mode);
        if (!fp) throw std::runtime_error("Не удалось открыть файл");
        std::cout << "[FileHandle] открыт\n";
    }
    ~FileHandle() {
        if (fp) { fclose(fp); std::cout << "[FileHandle] закрыт\n"; }
    }
    FILE* get() const { return fp; }
    // Запрещаем копирование (RAII)
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;
};

// ── Граф с shared_ptr (циклы через weak_ptr) ─────────────────
struct Node {
    int val;
    std::vector<std::shared_ptr<Node>> children;
    std::weak_ptr<Node> parent;   // weak — чтобы не было цикла!

    explicit Node(int v) : val(v) { std::cout << "[Node " << v << "]\n"; }
    ~Node() { std::cout << "[~Node " << val << "]\n"; }
};

void demoUnique() {
    std::cout << "\n=== unique_ptr ===\n";
    auto p1 = std::make_unique<Resource>("R1");
    p1->use();

    auto p2 = std::move(p1);    // передача владения
    if (!p1) std::cout << "p1 теперь nullptr\n";
    p2->use();

    // Массив через unique_ptr
    auto arr = std::make_unique<int[]>(5);
    for (int i = 0; i < 5; ++i) arr[i] = i*i;
    std::cout << "arr[3] = " << arr[3] << "\n";
}   // p2 (и ресурс) уничтожаются здесь

void demoShared() {
    std::cout << "\n=== shared_ptr ===\n";
    std::shared_ptr<Resource> sp1 = std::make_shared<Resource>("R2");
    std::cout << "use_count = " << sp1.use_count() << "\n";  // 1
    {
        auto sp2 = sp1;
        std::cout << "use_count = " << sp1.use_count() << "\n";  // 2
        sp2->use();
    }
    std::cout << "use_count = " << sp1.use_count() << "\n";  // 1
}

void demoWeak() {
    std::cout << "\n=== weak_ptr / граф ===\n";
    auto root  = std::make_shared<Node>(1);
    auto child = std::make_shared<Node>(2);
    root->children.push_back(child);
    child->parent = root;   // weak — не увеличивает счётчик

    if (auto p = child->parent.lock())
        std::cout << "Родитель: " << p->val << "\n";
}

int main() {
    demoUnique();
    demoShared();
    demoWeak();
    std::cout << "\n=== Конец main: всё удаляется ===\n";
    return 0;
}
// Компиляция: g++ -std=c++17 01_smart_pointers.cpp -o smart_ptr