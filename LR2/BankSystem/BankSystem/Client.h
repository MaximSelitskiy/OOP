#pragma once
#include "Person.h"
#include "Account.h"
class Client : public Person {
private:
	std::vector<Account*> accounts;
	std::string phoneNumber;
	int loyaltyPoints;
public:
	Client(std::string firstName,
		std::string secondName,
		std::string idNumber,
		std::string clientPhoneNumber) :
		Person(firstName, secondName, idNumber),
		phoneNumber(clientPhoneNumber) {}
	void addAccount(Account* account) {
		accounts.push_back(account);
	}
	void getDisplayInfo() const override {
		std::cout << "Клиент: " << firstName << ' ' << secondName << ' ' <<
			'\n'<<"ID Клиента: " <<  idNumber << std::endl;
	}
};