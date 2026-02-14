#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Employee.h"
class Department {
private:
	std::string address;
	std::vector <Employee*> staff;
public:
	Department(std::string addr) : address(addr) {}

	void addEmployee(Employee* employee) {
		staff.push_back(employee);
	}
	void displayDepartment() const{
		std::cout << "Филиал по адресу: " <<
			address << "\nСотрудников в штате: " << staff.size() << std::endl;
	}
};