// ============================================================
//  Паттерны проектирования: Singleton, Observer, Strategy
// ============================================================
//  GoF паттерны — фундамент хорошей архитектуры:
//    - Singleton:  единственный экземпляр класса
//    - Observer:   подписка на события
//    - Strategy:   взаимозаменяемые алгоритмы
// ============================================================

#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <functional>

// ═══════════════════════════════════════════════════════════════
// SINGLETON: Глобальный логгер
// ═══════════════════════════════════════════════════════════════
class Logger {
    std::vector<std::string> log_;
    Logger() { std::cout << "[Logger] создан\n"; }
public:
    static Logger& instance() {
        static Logger inst;   // создаётся один раз (thread-safe в C++11)
        return inst;
    }
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void log(const std::string& msg) {
        log_.push_back(msg);
        std::cout << "[LOG] " << msg << "\n";
    }
    void dump() const {
        std::cout << "=== История (" << log_.size() << ") ===\n";
        for (const auto& m : log_) std::cout << "  " << m << "\n";
    }
};

// ═══════════════════════════════════════════════════════════════
// OBSERVER: Система событий
// ═══════════════════════════════════════════════════════════════
class EventBus {
    std::vector<std::function<void(const std::string&)>> handlers_;
public:
    void subscribe(std::function<void(const std::string&)> handler) {
        handlers_.push_back(std::move(handler));
    }
    void publish(const std::string& event) {
        for (auto& h : handlers_) h(event);
    }
};

// ═══════════════════════════════════════════════════════════════
// STRATEGY: Сортировка с разными стратегиями
// ═══════════════════════════════════════════════════════════════
class SortStrategy {
public:
    virtual void sort(std::vector<int>& v) = 0;
    virtual std::string name() const = 0;
    virtual ~SortStrategy() = default;
};

class BubbleStrategy : public SortStrategy {
public:
    std::string name() const override { return "Пузырёк"; }
    void sort(std::vector<int>& v) override {
        for (int i = 0; i < (int)v.size()-1; ++i)
            for (int j = 0; j < (int)v.size()-i-1; ++j)
                if (v[j] > v[j+1]) std::swap(v[j], v[j+1]);
    }
};

class StdStrategy : public SortStrategy {
public:
    std::string name() const override { return "std::sort"; }
    void sort(std::vector<int>& v) override { std::sort(v.begin(), v.end()); }
};

class Sorter {
    std::unique_ptr<SortStrategy> strategy_;
public:
    explicit Sorter(std::unique_ptr<SortStrategy> s) : strategy_(std::move(s)) {}
    void setStrategy(std::unique_ptr<SortStrategy> s) { strategy_ = std::move(s); }

    void sort(std::vector<int>& v) {
        std::cout << "Стратегия: " << strategy_->name() << "\n";
        strategy_->sort(v);
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    }
};

int main() {
    std::cout << "=== SINGLETON ===\n";
    Logger::instance().log("Программа запущена");
    Logger::instance().log("Инициализация завершена");
    Logger::instance().dump();

    std::cout << "\n=== OBSERVER ===\n";
    EventBus bus;
    bus.subscribe([](const std::string& e){ std::cout << "[A] Событие: " << e << "\n"; });
    bus.subscribe([](const std::string& e){ std::cout << "[B] Реакция на: " << e << "\n"; });
    bus.publish("user_login");
    bus.publish("data_saved");

    std::cout << "\n=== STRATEGY ===\n";
    std::vector<int> data = {5, 2, 8, 1, 9, 3};
    Sorter sorter(std::make_unique<BubbleStrategy>());
    auto d1 = data;
    sorter.sort(d1);

    sorter.setStrategy(std::make_unique<StdStrategy>());
    auto d2 = data;
    sorter.sort(d2);

    return 0;
}
// Компиляция: g++ -std=c++17 01_singleton_observer_strategy.cpp -o patterns1