#include <iostream>
class Department {
private:
    std::string city;
    std::string address;

public:
    Department(std::string c, std::string a) : city(c), address(a) {}

    void displayDepartment() const {
        std::cout << "Филиал по адресу: " <<
            address << "\nРасполагается в городе: " << city << std::endl;
    }
};