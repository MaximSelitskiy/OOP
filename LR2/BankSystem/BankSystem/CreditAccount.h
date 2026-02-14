#pragma once
#include "Account.h"
class CreditAccount : public Account{
private:
	double creditLimit;
public:
	CreditAccount(std::string number, double initialBalance, double limit)
		: Account(number, initialBalance), creditLimit(limit) {}

	bool withdraw(double amount) override {
		if (amount > 0 && (balance - amount) >= creditLimit) {
			balance -= amount;
			logTransaction("Снятие (Кредит): -" + std::to_string(amount));
			return true;
		}
		else {
			return false;
		}
	}
};