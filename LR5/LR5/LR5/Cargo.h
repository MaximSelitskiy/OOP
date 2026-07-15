#pragma once
#include <string>
class Cargo {
public:
	std::string name;
	double weight;
	double costPerKg;

	Cargo(std::string n, double w, double c) : name(n), weight(w), costPerKg(c) {}

	double getBaseTransportCost() const {
		return weight * costPerKg;
	}
};
