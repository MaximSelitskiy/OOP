#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include "Cargo.h"
#include "DeliveryInfo.h"
#include "Transport.h"
#include "Fabrics.h"	
#include "Loader.h"

int main() {
	setlocale(LC_ALL, "Russian");
	ConfigLoader loader;
	loader.loadFromFile("logistic.csv");
	double distance = 500.0;
	int choice;
	std::cout << "Choose delivery variant (1-Land, 2-Water, 3-Air): ";
	std::cin >> choice;

	LogisticsFactory* factory = nullptr;
	switch (choice) {
	case 1: {
		factory = new LandLogisticsFactory();
		break;
	}
	case 2: {
		factory = new WaterLogisticsFactory();
		break;
	}
	case 3: {
		factory = new AirLogisticsFactory();
		break;
	}
	default: {
		std::cout << "Choice error!";
		return 1;
	}
	}
	Transport* transport = factory->getTransport(loader.availableTransport);

	if (transport && !loader.availableCargo.empty()) {
		std::vector<Cargo> order = { loader.availableCargo[0], loader.availableCargo[1] };
		DeliveryService::execute(order, transport, distance);
	}
	else {
		std::cout << "Couldnt find transport or cargo for an order." << std::endl;
	}

	delete factory;
	return 0;
}