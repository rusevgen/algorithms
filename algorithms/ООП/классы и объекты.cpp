// ============================================================
//  ООП: Классы и объекты
// ============================================================
//  Ключевые концепции:
//    - Объявление класса
//    - Конструкторы / деструкторы
//    - Методы и поля
//    - Статические члены
// ============================================================

#include <iostream>
#include <string>

class BankAccount {
private:
    std::string owner;
    double balance;
    int id;
    static int nextId;      // общий счётчик для всех объектов

public:
    BankAccount(const std::string& owner, double initialBalance = 0.0)
        : owner(owner), balance(initialBalance), id(nextId++) {
        std::cout << "[+] Счёт #" << id << " для " << owner << " создан\n";
    }

    ~BankAccount() {
        std::cout << "[-] Счёт #" << id << " закрыт\n";
    }

    void deposit(double amount) {
        if (amount > 0) balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    void print() const {
        std::cout << "Счёт #" << id << " | " << owner
                  << " | " << balance << " руб.\n";
    }

    double getBalance() const { return balance; }
    static int totalAccounts() { return nextId - 1000; }
};

int BankAccount::nextId = 1000;

int main() {
    BankAccount acc1("Иван", 5000.0);
    BankAccount acc2("Мария");

    acc1.deposit(2000);
    acc2.deposit(10000);
    acc1.withdraw(1500);

    acc1.print();
    acc2.print();

    std::cout << "Всего счетов: " << BankAccount::totalAccounts() << "\n";
    return 0;
}
// Компиляция: g++ -std=c++17 01_classes_objects.cpp -o classes