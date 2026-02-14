#pragma once
#include "Account.h"

class AccountSavings : public Account {
private:
	double interestRate;//процент ставка
public:
	AccountSavings(std::string  number, double initialBalance, double rate) :
		Account(number, initialBalance), interestRate(rate) {
	}
	bool withdraw(double amount) override {
		if (amount >= 0 && amount <= balance) {
			balance -= amount;
			logTransaction("Сняьте(Сберегательный): -" + std::to_string(amount));
			return true;
		}
		else {
			return false;
		}
	}
	void applyInterest() {
		double interest = balance * interestRate;
		balance += interest;
		logTransaction("Начисление процентов: +" + std::to_string(interest));
	}
};