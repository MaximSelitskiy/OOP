#pragma once
#include <iostream>
#include "DataLoader.h"
#include <pugixml.hpp> 

class XmlAdapter : public IDataAdapter {
private:
	DeliveryMode detectMode(const std::string& name) {
		if (name.find("(Land)") != std::string::npos) {
			return DeliveryMode::LAND;
		}
		if (name.find("(Water)") != std::string::npos) {
			return DeliveryMode::WATER;
		}
		if (name.find("(Air)") != std::string::npos) {
			return DeliveryMode::AIR;
		}
		return DeliveryMode::UNKNOWN;
	}

public:
	std::vector<Transport*> loadTransports(const std::string& filename) override {
		std::vector<Transport*> results;
		pugi::xml_document doc;
		if (!doc.load_file(filename.c_str())) {
			return results;
		}

		for (pugi::xml_node item : doc.child("data").children("transport")) {
			std::string name = item.attribute("name").value();
			results.push_back(new Transport(
				name,
				item.attribute("speed").as_double(),
				item.attribute("cost").as_double(),
				detectMode(name)
			));
		}
		std::cout << "[XmlAdapter] Transports loaded." << std::endl;
		return results;
	}

	std::vector<Cargo> loadCargo(const std::string& filename) override {
		std::vector<Cargo> results;
		pugi::xml_document doc;
		if (!doc.load_file(filename.c_str())) {
			return results;
		}

		for (pugi::xml_node item : doc.child("data").children("cargo")) {
			results.emplace_back(
				item.attribute("name").value(),
				item.attribute("weight").as_double(),
				item.attribute("cost").as_double()
			);
		}
		return results;
	}
};