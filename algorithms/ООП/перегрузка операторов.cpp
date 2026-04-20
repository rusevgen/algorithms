// ============================================================
//  ООП: Перегрузка операторов
// ============================================================
//  Ключевые концепции:
//    - Арифметические операторы (+, -, *, /)
//    - Операторы сравнения
//    - operator<< / operator>>
//    - operator[] и operator()
// ============================================================

#include <iostream>
#include <cmath>
#include <stdexcept>

class Vector2D {
public:
    double x, y;
    Vector2D(double x = 0, double y = 0) : x(x), y(y) {}

    Vector2D operator+(const Vector2D& o) const { return {x+o.x, y+o.y}; }
    Vector2D operator-(const Vector2D& o) const { return {x-o.x, y-o.y}; }
    Vector2D operator*(double s)          const { return {x*s, y*s}; }
    double   operator*(const Vector2D& o) const { return x*o.x + y*o.y; }  // скалярное произведение
    Vector2D operator-()                  const { return {-x, -y}; }

    Vector2D& operator+=(const Vector2D& o) { x+=o.x; y+=o.y; return *this; }

    bool operator==(const Vector2D& o) const { return x==o.x && y==o.y; }
    bool operator!=(const Vector2D& o) const { return !(*this == o); }

    double& operator[](int i) {
        if (i==0) return x; if (i==1) return y;
        throw std::out_of_range("Индекс вне диапазона");
    }

    double length() const { return std::sqrt(x*x + y*y); }

    friend std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }
    friend std::istream& operator>>(std::istream& is, Vector2D& v) {
        return is >> v.x >> v.y;
    }
};

Vector2D operator*(double s, const Vector2D& v) { return v * s; }

int main() {
    Vector2D a(3, 4), b(1, 2);
    std::cout << "a      = " << a << "\n";
    std::cout << "b      = " << b << "\n";
    std::cout << "a + b  = " << (a + b) << "\n";
    std::cout << "a * b  = " << (a * b) << "  (скалярное)\n";
    std::cout << "|a|    = " << a.length() << "\n";
    std::cout << "3 * a  = " << (3.0 * a) << "\n";
    std::cout << "a[0]   = " << a[0] << "\n";
    return 0;
}
// Компиляция: g++ -std=c++17 04_operator_overload.cpp -o operators