#include <iostream>
#include <vector>
#include "models.h"
#include "infrastructure.h"
#include "processor.h"
#include "staff.h"

// =========================================================
// Файл: main.cpp
// Описание: Точка входа в приложение с учетом SOLID.
// =========================================================

int main()
{
    // 1. Инициализация инфраструктуры (Зависимостей)
    RandomSQLDatabase db;
    SmtpMailer mailer("smtp.google.com");
    auto realDb = std::make_shared<RandomSQLDatabase>();
    auto cachedDb = std::make_shared<CachedOrderRepository>(realDb);
    auto multiNotifier = std::make_shared<NotificationComposite>();
    multiNotifier->AddService(std::make_shared<SmtpMailer>("smtp.google.com"));
    multiNotifier->AddService(std::make_shared<TelegrammMailer>());
    multiNotifier->AddService(std::make_shared<EventLogService>());
    // 2. Создание заказа
    //Order order{ "ORD-256-X",
    //            {{"1", "Thermal Clips", 1500},
    //            {"2", "UNATCO Pass Card", 50}},
    //            "Premium",
    //            "jeevacation@gmail.com",
    //            "Gold",
    //            {"Agartha", "33 Thomas Street", "[REDACTED]"},
    //};
    Order order = { "ORD-777", {{"1", "Thermal Clips", 1500},
                    {"2", "UNATCO Pass Card", 50}}, "Standard", "client@mail.com", "Gold",{"London", "Baker st", "1"}};

    // 3. Инициализация процессора через внедрение зависимостей (DIP)
    OrderProcessor processor(*cachedDb, *multiNotifier);

    // 4. Обработка заказа
    std::cout << "--- Starting SOLID Order Process ---\n";
    processor.Process(order);
    processor.Process(order);
    // 5. Работа с персоналом склада (Staff)
    std::cout << "\n--- Testing Warehouse Stuff ---\n";

    auto hm = new HumanManager{};
    auto rp = new RobotPacker{ "George Droid" };

    const std::vector<WarehouseWorker*> workers = { hm, rp };

    ManageWarehouse(workers);

    // 6. Корректное завершение программы 
    delete hm;
    delete rp;

    return 0;
}