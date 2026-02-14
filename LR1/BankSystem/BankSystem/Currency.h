#include <string>
class Currency {
private:
    std::string code;
    double rateToUsd;

public:
    Currency(std::string c, double r) : code(c), rateToUsd(r) {}

    double convert(double amount) const { return amount * rateToUsd; }
};