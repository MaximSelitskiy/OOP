#pragma once
enum class DeliveryMode { LAND, WATER, AIR, UNKNOWN };

#include <vector>
#include <iostream>
#include <iomanip>
#include "Transport.h"
#include "Cargo.h"
class DeliveryService {
public:
	static void execute(const std::vector<Cargo>& items, Transport* transport, double distance) {
		double cargoCostSum = 0;
		for (const auto& item : items) {
			cargoCostSum += item.getBaseTransportCost();
		}

		double totalPrice = cargoCostSum + (distance * transport->overheadPerKm);
		double travelTime = distance / transport->speed;

		std::cout << "\n===== RESULTS =====" << std::endl;
		std::cout << "Chosen transport: " << transport->name << std::endl;
		std::cout << "Distance: " << distance << " km" << std::endl;
		std::cout << "Totsl cost (P): " << std::fixed << std::setprecision(2) << totalPrice << " $." << std::endl;
		std::cout << "Time in travel: " << travelTime << " h." << std::endl;
	}
};