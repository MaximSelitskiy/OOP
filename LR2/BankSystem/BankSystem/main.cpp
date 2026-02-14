#include <iostream>
#include "Employee.h"
#include "AccountSavings.h"
#include "CreditAccount.h"
#include "Account.h"
#include "Bank.h"
#include "Department.h"
#include "Card.h"

int main() {
	setlocale(LC_ALL, "Russian");

	Bank myBank("BSUIR_Bank");
	Department* department = new Department("Brovky,6");
	Employee* manager = new Employee("Максим", "Селицкий", "MP15629", "manager",5600,7);
	department->addEmployee(manager);
	myBank.addDepartment(department);

	myBank.registerClient("Владимир", "Ленчевский", "MP789656", "+375297390927");
	Client* vova = new Client("Владимир", "Ленчевский", "MP789656", "+375297390927");

	Account* savings = new AccountSavings("SA6742", 5903, 0.06);
	Account* credit = new CreditAccount("CR9823", 0.0, 500);

	vova->addAccount(savings);
	vova->addAccount(credit);

	Card myCard("1234-5678-2355", 1234, savings);

	std::cout << "\n-----------Информация-----------\n";
	vova->getDisplayInfo();

	std::cout << "Попытка оплаты 200 руб..." << std::endl;
	if (myCard.pay(200, 1234)) {
		std::cout << "Оплата прошла успешно! Новый баланс: " << myCard.getBalance() << "RUB" << std::endl;
	}

	std::cout << "Статус счетов" << std::endl;
	std::cout << *savings << std::endl;
	std::cout << *credit << std::endl;

	static_cast<AccountSavings*>(savings)->applyInterest();
	std::cout << "После начисления процентов: " << *savings << std::endl;

	delete manager;
	delete department;
	delete savings;
	delete credit;
	delete vova;

	return 0;
}