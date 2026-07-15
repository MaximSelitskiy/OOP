#pragma once
enum class DeliveryMode { LAND, WATER, AIR, UNKNOWN };

#include <vector>
#include <iostream>
#include <iomanip>
#include "Transport.h"
#include "Cargo.h"
struct DeliveryResult {
	std::string transportName;
	double totalPrice;
	double totalTime;
};
class DeliveryService {
public:
	static DeliveryResult execute(const std::vector<Cargo>& items,const Transport* transport, double distance) {
		double cargoCostSum = 0;
		for (const auto& item : items) {
			cargoCostSum += item.getBaseTransportCost();
		}

		double totalPrice = cargoCostSum + (distance * transport->overheadPerKm);
		double travelTime = distance / transport->speed;
		DeliveryResult result;
		result.totalPrice = totalPrice;
		result.totalTime = travelTime;
		result.transportName = transport->name;
		return result;
	}
	static std::vector<DeliveryResult> calculateAll(const std::vector<Cargo>& cargoList, const std::vector<Transport*>& allTransports, double distance) {
		std::vector<DeliveryResult> results;
		for (const auto* t : allTransports) {
			if (t) { 
				results.push_back(execute(cargoList, t, distance));
			}
		}
		return results;
	}
};
