#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <windows.h>

// Базовый класс Transport
class Transport {
protected:
    std::string type;
    double speed; // скорость в км/ч

public:
    Transport(const std::string& t, double s) : type(t), speed(s) {}

    virtual ~Transport() = default;

    std::string getType() const { return type; }
    double getSpeed() const { return speed; }
};

// Производный класс Bus
class Bus : public Transport {
private:
    int capacity;   // вместимость (количество пассажиров)
    std::string route; // номер маршрута


public:
    Bus(const std::string& t, double s, int cap, const std::string& r)
        : Transport(t, s), capacity(cap), route(r) {}


    int getCapacity() const { return capacity; }
    std::string getRoute() const { return route; }

    // 1. Метод подсчёта эффективности: скорость ? вместимость
    double calculateEfficiency() const {
        return speed * capacity;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    // 1. Создаём вектор автобусов
    std::vector<Bus> buses = {
        Bus("Автобус", 60.0, 50, "15А"),
        Bus("Автобус", 55.0, 45, "7"),
        Bus("Автобус", 65.0, 55, "22"),
        Bus("Автобус", 58.0, 48, "10Б"),
        Bus("Автобус", 70.0, 60, "5"),
        Bus("Автобус", 52.0, 40, "33"),
        Bus("Автобус", 62.0, 52, "8"),
        Bus("Автобус", 56.0, 46, "12"),
        Bus("Автобус", 68.0, 58, "9"),
        Bus("Автобус", 54.0, 44, "25")
    };

    // 2. Находим автобус с максимальной эффективностью
    auto maxEffBusIt = std::max_element(buses.begin(), buses.end(),
        [](const Bus& a, const Bus& b) {
            return a.calculateEfficiency() < b.calculateEfficiency();
        });

    if (maxEffBusIt != buses.end()) {
        std::cout << "Автобус с максимальной эффективностью:\n";
        std::cout << "Маршрут: " << maxEffBusIt->getRoute() << "\n";
        std::cout << "Вместимость: " << maxEffBusIt->getCapacity() << "\n";
        std::cout << "Скорость: " << maxEffBusIt->getSpeed() << " км/ч\n";
        std::cout << "Эффективность: " << maxEffBusIt->calculateEfficiency() << " (пассаж.?км/ч)\n";
    }

    // 3. Сортируем автобусы по номеру маршрута (лексикографически)
    std::sort(buses.begin(), buses.end(),
        [](const Bus& a, const Bus& b) {
            return a.getRoute() < b.getRoute();
        });

    // Выводим отсортированный список
    std::cout << "\nАвтобусы, отсортированные по маршруту:\n";
    for (const auto& bus : buses) {
        std::cout << "Маршрут: " << bus.getRoute() << ", Вместимость: " << bus.getCapacity() << std::endl;
    }
}