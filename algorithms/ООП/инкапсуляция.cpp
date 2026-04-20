// ============================================================
//  ООП: Инкапсуляция и аксессоры
// ============================================================
//  Ключевые концепции:
//    - private / protected / public
//    - Геттеры и сеттеры с валидацией
//    - friend функции
//    - const-корректность методов
// ============================================================

#include <iostream>
#include <string>
#include <stdexcept>

class Temperature {
    double celsius;

    static void validate(double c) {
        if (c < -273.15)
            throw std::invalid_argument("Температура ниже абсолютного нуля!");
    }

public:
    explicit Temperature(double c = 0.0) { validate(c); celsius = c; }

    double getCelsius()    const { return celsius; }
    double getFahrenheit() const { return celsius * 9.0/5.0 + 32; }
    double getKelvin()     const { return celsius + 273.15; }

    void setCelsius(double c)    { validate(c); celsius = c; }
    void setFahrenheit(double f) { setCelsius((f - 32) * 5.0/9.0); }
    void setKelvin(double k)     { setCelsius(k - 273.15); }

    bool operator<(const Temperature& o) const { return celsius < o.celsius; }
    bool operator>(const Temperature& o) const { return celsius > o.celsius; }

    friend std::ostream& operator<<(std::ostream& os, const Temperature& t) {
        return os << t.getCelsius() << "°C = "
                  << t.getFahrenheit() << "°F = "
                  << t.getKelvin() << "K";
    }
};

int main() {
    Temperature boiling(100.0), freezing(0.0), absolute(-273.15);
    std::cout << "Кипение:         " << boiling  << "\n";
    std::cout << "Замерзание:      " << freezing << "\n";
    std::cout << "Абсолютный нуль: " << absolute << "\n";

    try {
        Temperature bad(-300.0);
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }

    std::cout << "100°C > 0°C: " << (boiling > freezing ? "да" : "нет") << "\n";
    return 0;
}
// Компиляция: g++ -std=c++17 05_encapsulation_accessors.cpp -o encapsulation