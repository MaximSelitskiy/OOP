#include <string>
#include <iostream>

class Account {
private:
    std::string number;
    double balance;
    int type; 

public:
    Account(std::string num, double bal, int t) : number(num), balance(bal), type(t) {}

    void deposit(double amount) {
        if (amount > 0) balance += amount;
    }

    bool withdraw(double amount) {
        if (type == 1) { 
            if (amount <= balance) {
                balance -= amount;
                return true;
            }
        }
        else if (type == 2) {
            if (balance - amount >= -500) {
                balance -= amount;
                return true;
            }
        }
        return false;
    }

    double getBalance() const { return balance; }
    std::string getAccountNumber() const { return number; }
};