// ============================================================
//  ООП: Полиморфизм
// ============================================================
//  Ключевые концепции:
//    - virtual / override / = 0
//    - Полиморфизм через указатели / ссылки
//    - dynamic_cast
//    - typeid
// ============================================================

#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

class Shape {
public:
    virtual double area()      const = 0;
    virtual double perimeter() const = 0;
    virtual void print() const {
        std::cout << typeid(*this).name()
                  << " | S=" << area()
                  << " | P=" << perimeter() << "\n";
    }
    virtual ~Shape() = default;
};

class Circle : public Shape {
    double r;
public:
    explicit Circle(double r) : r(r) {}
    double area()      const override { return M_PI * r * r; }
    double perimeter() const override { return 2 * M_PI * r; }
};

class Rectangle : public Shape {
    double w, h;
public:
    Rectangle(double w, double h) : w(w), h(h) {}
    double area()      const override { return w * h; }
    double perimeter() const override { return 2 * (w + h); }
};

class Triangle : public Shape {
    double a, b, c;
public:
    Triangle(double a, double b, double c) : a(a), b(b), c(c) {}
    double area() const override {
        double s = (a + b + c) / 2;
        return std::sqrt(s*(s-a)*(s-b)*(s-c));  // формула Герона
    }
    double perimeter() const override { return a + b + c; }
};

double totalArea(const std::vector<std::unique_ptr<Shape>>& shapes) {
    double total = 0;
    for (const auto& s : shapes) total += s->area();
    return total;
}

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(5.0));
    shapes.push_back(std::make_unique<Rectangle>(4.0, 6.0));
    shapes.push_back(std::make_unique<Triangle>(3.0, 4.0, 5.0));

    for (const auto& s : shapes) s->print();
    std::cout << "Суммарная площадь: " << totalArea(shapes) << "\n";

    // dynamic_cast пример
    Shape* ptr = shapes[0].get();
    if (auto* c = dynamic_cast<Circle*>(ptr))
        std::cout << "Это точно круг!\n";

    return 0;
}
// Компиляция: g++ -std=c++17 03_polymorphism.cpp -o polymorphism