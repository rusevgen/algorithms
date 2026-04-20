// ============================================================
//  ООП: Наследование
// ============================================================
//  Ключевые концепции:
//    - Одиночное и многоуровневое наследование
//    - protected поля
//    - Вызов конструктора базового класса
//    - override и virtual
// ============================================================

#include <iostream>
#include <string>

class Animal {
protected:
    std::string name;
    int age;
public:
    Animal(const std::string& n, int a) : name(n), age(a) {}
    virtual void speak() const = 0;
    virtual void info() const {
        std::cout << "Имя: " << name << ", Возраст: " << age << "\n";
    }
    virtual ~Animal() = default;
};

class Pet : public Animal {
protected:
    std::string owner;
public:
    Pet(const std::string& n, int a, const std::string& o)
        : Animal(n, a), owner(o) {}
    void info() const override {
        Animal::info();
        std::cout << "Хозяин: " << owner << "\n";
    }
};

class Dog : public Pet {
    std::string breed;
public:
    Dog(const std::string& n, int a, const std::string& o, const std::string& b)
        : Pet(n, a, o), breed(b) {}
    void speak() const override { std::cout << name << ": Гав!\n"; }
    void info() const override {
        Pet::info();
        std::cout << "Порода: " << breed << "\n";
    }
};

class Cat : public Pet {
public:
    Cat(const std::string& n, int a, const std::string& o) : Pet(n, a, o) {}
    void speak() const override { std::cout << name << ": Мяу!\n"; }
};

int main() {
    Dog dog("Рекс", 3, "Иван", "Лабрадор");
    Cat cat("Мурка", 2, "Мария");

    dog.info(); dog.speak();
    std::cout << "---\n";
    cat.info(); cat.speak();
    return 0;
}
// Компиляция: g++ -std=c++17 02_inheritance.cpp -o inheritance