#include <vector>

class Bank {
private:
    std::string bankName;
    std::vector<Account> allAccounts; 
    std::vector<Person> allPeople;

public:
    Bank(std::string name) : bankName(name) {}

    void addAccount(Account acc) { allAccounts.push_back(acc); }
    void addPerson(Person p) { allPeople.push_back(p); }

    void showStatus() const {
        std::cout << "Банк: " << bankName << "\nВсего счетов: " << allAccounts.size() << std::endl;
    }
};