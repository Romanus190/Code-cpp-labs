#include <iostream>
#include <utility>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <windows.h>

// Структура "Клиент отеля"
struct Client {
    std::string fullName;    // ФИО
    int roomNumber;          // номер комнаты
    int daysStayed;          // дней проживания

    // Конструктор для удобства
    Client(std::string  name, const int room, const int days)
    : fullName(std::move(name)), roomNumber(room), daysStayed(days) {}
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    // 1. Создаём вектор клиентов
    std::vector<Client> clients = {
        Client("Соболев Иван Михайлович", 101, 5),
        Client("Петрова Анна Сергеевна", 205, 12),
        Client("Сидоров Алексей Михайлович", 310, 3),
        Client("Сухова Мария Владимировна", 115, 8),
        Client("Волков Сергей Петрович", 220, 15),
        Client("Морозова Елена Николаевна", 305, 7),
        Client("Алексеев Сергей Михайлович", 108, 10)
    };

    // 2. Находим клиента, прожившего дольше всех
    auto longestStayIt =
        std::max_element(clients.begin(),
        clients.end(),
        [](const Client& a, const Client& b) {
            return a.daysStayed < b.daysStayed;
        });

    if (longestStayIt != clients.end()) {
        std::cout << "Клиент, проживший дольше всех:\n";
        std::cout << "ФИО: " << longestStayIt->fullName << "\n";
        std::cout << "Номер комнаты: " << longestStayIt->roomNumber << "\n";
        std::cout << "Дней проживания: " << longestStayIt->daysStayed << "\n";
    }

    // 3. Подсчитываем общее количество прожитых дней
    int totalDays = std::accumulate(clients.begin(), clients.end(), 0,
        [](int sum, const Client& client) {
            return sum + client.daysStayed;
        });
    std::cout << "\nОбщее количество прожитых дней: " << totalDays << "\n";

    return 0;
}
