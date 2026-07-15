#pragma once
#include <fstream>
#include <vector>
#include <string>
#include "Transport.h"
#include "Cargo.h"
class ConfigLoader {
public:
	std::vector<Cargo> availableCargo;
	std::vector<Transport*> availableTransport;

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

	void loadFromFile(const std::string& filename) {
		std::ifstream file(filename);
		std::string line;
		while (std::getline(file, line)) {
			if (line.empty()) {
				continue;
			}
			std::stringstream ss(line);
			std::string token, type;
			std::vector<std::string> tokens;
			while (std::getline(ss, token, ';')) {
				tokens.push_back(token);
			}

			if (tokens[0] == "cargo") {
				availableCargo.emplace_back(tokens[1], std::stod(tokens[2]), std::stod(tokens[3]));
			}
			else if (tokens[0] == "transport") {
				availableTransport.push_back(new Transport(tokens[1], std::stod(tokens[4]),
					std::stod(tokens[5]), detectMode(tokens[1])));
			}
		}
	}

	~ConfigLoader() {
		for (auto t : availableTransport) {
			delete t;
		}
	}
};