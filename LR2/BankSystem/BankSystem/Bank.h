#pragma once
#include "Department.h"
#include "Employee.h"
#include "Client.h"
#include <string>
class Bank {
private:
	std::string bankName;
	std::vector <Client*> clients;
	std::vector<Employee*> employees;
	std::vector<Department*> departments;
	double totalAssets;
public:
	Bank(std::string bankName) : bankName(bankName), totalAssets(0) {}
	void addClient(Client* client) {
		clients.push_back(client);
	}
	void addDepartment(Department* department) {
		departments.push_back(department);
	}
	void addAssets(double amount) {
		totalAssets += amount;
	}
	void registerClient(Client* client) {
		clients.push_back(client);
	}
	void registerClient(std::string firstName, std::string secondName,std::string idNumber, std::string phoneNumber) {
		Client* newClient = new Client(firstName, secondName, idNumber, phoneNumber);
		clients.push_back(newClient);
	}
};