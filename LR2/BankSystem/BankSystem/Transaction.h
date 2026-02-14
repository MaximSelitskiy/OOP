#pragma once
#include <string>
#include <iostream>

class Transaction {
private:
    std::string type;
    double amount;
    std::string date;

public:
    Transaction(std::string type, double amount, std::string date)
        : type(type), amount(amount), date(date) {
    }
};