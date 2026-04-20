// ============================================================
//  Паттерны проектирования: Factory, Builder, Decorator
// ============================================================
//  GoF паттерны:
//    - Factory Method:  создание объектов через интерфейс
//    - Builder:         пошаговое конструирование сложных объектов
//    - Decorator:       динамическое добавление поведения
// ============================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// ═══════════════════════════════════════════════════════════════
// FACTORY METHOD: Создание транспортных средств
// ═══════════════════════════════════════════════════════════════
class Transport {
public:
    virtual void deliver() const = 0;
    virtual ~Transport() = default;
};

class Truck  : public Transport {
public: void deliver() const override { std::cout << "[Грузовик] доставка по дороге\n"; }
};
class Ship   : public Transport {
public: void deliver() const override { std::cout << "[Корабль] доставка морем\n"; }
};
class Plane  : public Transport {
public: void deliver() const override { std::cout << "[Самолёт] авиадоставка\n"; }
};

class Logistics {
public:
    virtual std::unique_ptr<Transport> createTransport() = 0;
    void planDelivery() {
        auto t = createTransport();
        std::cout << "Планирование: ";
        t->deliver();
    }
    virtual ~Logistics() = default;
};

class RoadLogistics : public Logistics {
public: std::unique_ptr<Transport> createTransport() override { return std::make_unique<Truck>(); }
};
class SeaLogistics : public Logistics {
public: std::unique_ptr<Transport> createTransport() override { return std::make_unique<Ship>(); }
};

// ═══════════════════════════════════════════════════════════════
// BUILDER: Строитель пиццы
// ═══════════════════════════════════════════════════════════════
struct Pizza {
    std::string dough, sauce;
    std::vector<std::string> toppings;

    void print() const {
        std::cout << "Пицца: тесто=" << dough << " соус=" << sauce << " начинки=[";
        for (const auto& t : toppings) std::cout << t << " ";
        std::cout << "]\n";
    }
};

class PizzaBuilder {
    Pizza pizza;
public:
    PizzaBuilder& setDough(const std::string& d)   { pizza.dough = d; return *this; }
    PizzaBuilder& setSauce(const std::string& s)   { pizza.sauce = s; return *this; }
    PizzaBuilder& addTopping(const std::string& t) { pizza.toppings.push_back(t); return *this; }
    Pizza build() { return std::move(pizza); }
};

// ═══════════════════════════════════════════════════════════════
// DECORATOR: Кофейня
// ═══════════════════════════════════════════════════════════════
class Coffee {
public:
    virtual double cost()       const = 0;
    virtual std::string desc()  const = 0;
    virtual ~Coffee() = default;
};

class Espresso : public Coffee {
public:
    double cost()      const override { return 1.99; }
    std::string desc() const override { return "Эспрессо"; }
};

// Базовый декоратор
class CoffeeDecorator : public Coffee {
protected:
    std::unique_ptr<Coffee> base;
public:
    explicit CoffeeDecorator(std::unique_ptr<Coffee> c) : base(std::move(c)) {}
};

class MilkDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    double cost()      const override { return base->cost() + 0.25; }
    std::string desc() const override { return base->desc() + " + молоко"; }
};

class SugarDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    double cost()      const override { return base->cost() + 0.10; }
    std::string desc() const override { return base->desc() + " + сахар"; }
};

class WhipDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    double cost()      const override { return base->cost() + 0.50; }
    std::string desc() const override { return base->desc() + " + взбитые сливки"; }
};

int main() {
    std::cout << "=== FACTORY ===\n";
    RoadLogistics road; road.planDelivery();
    SeaLogistics  sea;  sea.planDelivery();

    std::cout << "\n=== BUILDER ===\n";
    Pizza margherita = PizzaBuilder()
        .setDough("тонкое")
        .setSauce("томатный")
        .addTopping("моцарелла")
        .addTopping("базилик")
        .build();
    margherita.print();

    Pizza bbq = PizzaBuilder()
        .setDough("толстое")
        .setSauce("BBQ")
        .addTopping("курица")
        .addTopping("лук")
        .addTopping("перец")
        .build();
    bbq.print();

    std::cout << "\n=== DECORATOR ===\n";
    // Эспрессо + молоко + сахар + взбитые сливки
    auto coffee = std::make_unique<Espresso>();
    auto fancy = std::make_unique<WhipDecorator>(
                    std::make_unique<SugarDecorator>(
                        std::make_unique<MilkDecorator>(
                            std::move(coffee))));
    std::cout << fancy->desc() << " = " << fancy->cost() << " $\n";

    return 0;
}
// Компиляция: g++ -std=c++17 02_factory_builder_decorator.cpp -o patterns2