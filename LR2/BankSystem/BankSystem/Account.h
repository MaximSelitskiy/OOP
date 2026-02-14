#pragma once
#include <iostream>
#include <string>
#include <vector>

class Account {
protected:// открыт для наследников
	std::string accountNumber;
	double balance;
	std::vector <std::string> transactionHistory;
public:
	Account(std::string number, double initializeBalance) : accountNumber(number), balance(initializeBalance) {}
	virtual ~Account() {}
	void deposit(double amount) {
		if (amount > 0) {
			balance += amount;
		}
	}

	virtual bool withdraw(double amount) = 0;

	double getBalance() const { return balance; }//не изменяем объект, который возвращаем
	std::string getAccountNumber() const{ return accountNumber; }

protected:
	void logTransaction(std::string transaction) {
		transactionHistory.push_back(transaction);
	}
};
std::ostream& operator<<(std::ostream& os, const Account& acc) {
	os << "Счет " << acc.getAccountNumber() <<'\n'<<
		" | Баланс: " << acc.getBalance() << " USD";
	return os;
}