#pragma once
#include "Person.h"
#include <stdexcept>
class Employee : public Person {
private:
	std::string position;
	double salary;
	int id;
public:
	Employee(std::string firstName,
		std::string secondName,
		std::string idNumber,
		std::string employeePosition,
		double employeeSalary,
		int employeeId) :
		Person(firstName, secondName, idNumber),
		position(employeePosition),
		salary(employeeSalary),
		id(employeeId) {}
	void setNewSalary(double newSalary) {
		if (newSalary > 0) {
			salary = newSalary;
		}
		else {
			throw std::runtime_error("Too low salary! >:");
		}
	}
	void getDisplayInfo() const override {
		std::cout << "Работник: " << firstName << ' ' << secondName << ' ' <<
			'\n' << "ID Работника: " << idNumber << std::endl;
	}
};