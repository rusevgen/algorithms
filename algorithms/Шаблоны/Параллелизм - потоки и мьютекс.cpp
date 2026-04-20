// ============================================================
//  Конкурентность: Потоки, мьютексы, атомики
// ============================================================
//  Ключевые концепции:
//    - std::thread
//    - std::mutex / std::lock_guard
//    - std::atomic
//    - std::condition_variable
//    - Producer-Consumer паттерн
// ============================================================

#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include <vector>
#include <queue>
#include <chrono>

// ── 1. Гонка данных и мьютекс ─────────────────────────────────
std::mutex mtx;
long long counter_unsafe = 0;
std::atomic<long long> counter_atomic{0};

void incrementUnsafe(int times) {
    for (int i = 0; i < times; ++i) ++counter_unsafe;
}

void incrementSafe(int times) {
    for (int i = 0; i < times; ++i) {
        std::lock_guard<std::mutex> lock(mtx);
        ++counter_unsafe;
    }
}

void incrementAtomic(int times) {
    for (int i = 0; i < times; ++i) ++counter_atomic;
}

// ── 2. Producer-Consumer ─────────────────────────────────────
std::queue<int> buffer;
std::mutex buf_mtx;
std::condition_variable cv;
bool done = false;

void producer(int count) {
    for (int i = 0; i < count; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        {
            std::lock_guard<std::mutex> lock(buf_mtx);
            buffer.push(i);
            std::cout << "[Producer] -> " << i << "\n";
        }
        cv.notify_one();
    }
    {
        std::lock_guard<std::mutex> lock(buf_mtx);
        done = true;
    }
    cv.notify_all();
}

void consumer(int id) {
    while (true) {
        std::unique_lock<std::mutex> lock(buf_mtx);
        cv.wait(lock, []{ return !buffer.empty() || done; });

        while (!buffer.empty()) {
            int val = buffer.front(); buffer.pop();
            lock.unlock();
            std::cout << "[Consumer " << id << "] <- " << val << "\n";
            lock.lock();
        }
        if (done && buffer.empty()) break;
    }
}

int main() {
    const int N = 100000;
    const int T = 4;

    std::cout << "=== Атомик (правильно) ===\n";
    std::vector<std::thread> threads;
    for (int i = 0; i < T; ++i)
        threads.emplace_back(incrementAtomic, N/T);
    for (auto& t : threads) t.join();
    std::cout << "Ожидалось: " << N << ", Получено: " << counter_atomic << "\n";

    std::cout << "\n=== Producer-Consumer (5 элементов) ===\n";
    std::thread prod(producer, 5);
    std::thread cons1(consumer, 1);
    std::thread cons2(consumer, 2);
    prod.join();
    cons1.join();
    cons2.join();

    return 0;
}
// Компиляция: g++ -std=c++17 01_threads.cpp -lpthread -o threads