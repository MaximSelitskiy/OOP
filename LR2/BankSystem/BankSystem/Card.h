#pragma once
#include "Account.h"
#include <string>
#include <iostream>

class Card {
private:
    std::string cardNumber;  
    int pinCode;
    Account* linkedAccount;
public:
    Card(std::string crdNmbr, int pcde, Account* acc) :
        cardNumber(crdNmbr),
        pinCode(pcde),
        linkedAccount(acc) {}
    bool pay(double amount,int enteredPin) {
        if (enteredPin != pinCode) {
            std::cout << "Неверный PIN!" << std::endl;
            return false;
        }
        return linkedAccount->withdraw(amount);
    }
    void deposit(double amount) {
        linkedAccount->deposit(amount);
    }
    double getBalance() const {
        return linkedAccount->getBalance();
    }
};