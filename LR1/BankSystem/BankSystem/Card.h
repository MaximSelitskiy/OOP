class Card {
private:
    std::string cardNumber;
    std::string linkedAccountNumber; 
    int pinCode;

public:
    Card(std::string cardNum, std::string accNum, int p)
        : cardNumber(cardNum), linkedAccountNumber(accNum), pinCode(p) {
    }

    bool checkPin(int inputPin) const { return pinCode == inputPin; }
    std::string getLinkedAccount() const { return linkedAccountNumber; }
};