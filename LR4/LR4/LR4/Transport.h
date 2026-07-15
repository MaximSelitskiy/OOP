#pragma once
#include <string>
#include "DeliveryInfo.h"
class Transport {
public:
	std::string name;
	double overheadPerKm;
	double speed;
	DeliveryMode mode;

	Transport(std::string n, double o, double s, DeliveryMode m)
		: name(n), overheadPerKm(o), speed(s), mode(m) {
	}
	virtual ~Transport() = default;
};