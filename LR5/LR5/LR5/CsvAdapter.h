#pragma once
#include <fstream>
#include <sstream>
#include <iostream>
#include "DataLoader.h"

class CsvAdapter : public IDataAdapter {
private:
	DeliveryMode detectMode(const std::string& name) {
		if (name.find("(Land)") != std::string::npos) return DeliveryMode::LAND;
		if (name.find("(Water)") != std::string::npos) return DeliveryMode::WATER;
		if (name.find("(Air)") != std::string::npos) return DeliveryMode::AIR;
		return DeliveryMode::UNKNOWN;
	}

public:
	std::vector<Transport*> loadTransports(const std::string& filename) override {
		std::vector<Transport*> results;
		std::ifstream file(filename);
		if (!file.is_open()) {
			return results;
		}

		std::string line;
		while (std::getline(file, line)) {
			if (line.empty()) {
				continue;
			}
			std::stringstream ss(line);
			std::string token;
			std::vector<std::string> tokens;
			while (std::getline(ss, token, ';')) tokens.push_back(token);

			if (tokens.size() > 5 && tokens[0] == "transport") {
				results.push_back(new Transport(tokens[1], std::stod(tokens[4]),
					std::stod(tokens[5]), detectMode(tokens[1])));
			}
		}
		std::cout << "-> CSV Transports imported successfully.\n";
		return results;
	}

	std::vector<Cargo> loadCargo(const std::string& filename) override {
		std::vector<Cargo> results;
		std::ifstream file(filename);
		if (!file.is_open()) {
			return results;
		}

		std::string line;
		while (std::getline(file, line)) {
			if (line.empty()) {
				continue;
			}
			std::stringstream ss(line);
			std::string token;
			std::vector<std::string> tokens;
			while (std::getline(ss, token, ';')) tokens.push_back(token);

			if (tokens.size() > 3 && tokens[0] == "cargo") {
				results.emplace_back(tokens[1], std::stod(tokens[2]), std::stod(tokens[3]));
			}
		}
		std::cout << "-> CSV Cargo imported successfully.\n";
		return results;
	}
};