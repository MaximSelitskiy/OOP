class Loan {
private:
    double debt;
    double rate;

public:
    Loan(double d, double r) : debt(d), rate(r) {}

    void applyMonthlyRate() { debt += debt * rate; }
    double getDebt() const { return debt; }
};