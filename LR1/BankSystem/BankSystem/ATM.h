class ATM {
private:
    std::string location;
    double cashReserve;

public:
    ATM(std::string loc, double cash) : location(loc), cashReserve(cash) {}

    void refill(double amount) { cashReserve += amount; }
    double getCash() const { return cashReserve; }
};