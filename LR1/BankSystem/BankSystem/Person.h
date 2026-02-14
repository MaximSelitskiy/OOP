#include <string>
#include <iostream>
class Person {
private:
    std::string name;
    std::string role;
    std::string info; 

public:
    Person(std::string n, std::string r, std::string i)
        : name(n), role(r), info(i) {
    }

    void getDisplayInfo() const {
        std::cout << role << ": " << name << " (" << info << ")" << std::endl;
    }
};