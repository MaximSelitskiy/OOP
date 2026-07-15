#include <iostream>
#include <vector>
#include <string>
#include "Account.h"
#include "Person.h"
#include "Bank.h"
#include "Department.h"
#include "Card.h"
#include "Transaction.h"
#include "ATM.h"
#include "Loan.h"
#include "Currency.h"
#include "SupportTicket.h"

int main() {
    setlocale(LC_ALL, "Russian");

    Bank myBank("BSUIR_Bank");
    Department department("Minsk", "Brovky,6");
    ATM cityATM("Аэропорт", 10000.0);

    Person vova("Владимир", "Клиент", "+375297390927");
    Person manager("Анна", "Работник", "Мэнеджер");
    myBank.addPerson(vova);
    myBank.addPerson(manager);

    Account myAcc("ACC-777", 5000, 1);
    Currency usdToRub("USD/RUB", 92.5);

    std::cout << "Баланс в USD: " << myAcc.getBalance() << std::endl;
    std::cout << "Баланс в рублях: " << usdToRub.convert(myAcc.getBalance()) << std::endl;

    Card travelCard("1234-5678-2355", "ACC-777", 5903);
    Loan carLoan(15000.0, 0.12);

    std::cout << "\n-----------Снятие наличных-----------" << std::endl;
    double cashStep = 1000.0;

    if (travelCard.checkPin(5903)) { 
        if (cityATM.getCash() >= cashStep) { 
            if (myAcc.withdraw(cashStep)) { 
                cityATM.refill(-cashStep); 

                Transaction transaction("ACC-777", "ATM_01", cashStep);
                transaction.logTransaction();

                std::cout << "Выдача прошла успешно!" << std::endl;
            }
        }
    }

    std::cout << "\n-----------Техподдержка-----------" << std::endl;
    SupportTicket issue(101, "Не пришло СМС о транзакции");
    std::cout << "Создан тикет No101. Статус: В обработке." << std::endl;
    issue.close();
    std::cout << "Создан тикет No101. Статус: Решено." << std::endl;

    std::cout << "\n-----------Статус счетов-----------"<< std::endl;
    myBank.showStatus();
    std::cout << "Долг по кредиту после начисления %: " << carLoan.getDebt() + (carLoan.getDebt() * 0.12) << std::endl;

    return 0;
}