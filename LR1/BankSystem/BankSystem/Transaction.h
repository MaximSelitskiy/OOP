#include <string>
#include <iostream>
class Transaction {
private:
    std::string sender;
    std::string receiver;
    double amount;

public:
    Transaction(std::string s, std::string r, double amt)
        : sender(s), receiver(r), amount(amt) {
    }

    void logTransaction() const {
        std::cout << "Перевод: " << sender << " -> " << receiver << " : " << amount << std::endl;
    }
};