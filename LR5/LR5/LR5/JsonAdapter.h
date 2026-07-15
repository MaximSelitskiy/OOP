#pragma once
#include <fstream>
#include <iostream>
#include <vector>
#include "DataLoader.h"
#include <nlohmann/json.hpp> 

using json = nlohmann::json;

class JsonAdapter : public IDataAdapter {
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
        if (!file.is_open()) return results;

        try {
            json data;
            file >> data;

            for (auto& item : data) {
                if (item.contains("type") && item["type"] == "transport") {
                    std::string name = item["name"];

                    results.push_back(new Transport(
                        name,
                        item.at("consumption").get<double>(),
                        item.at("speed").get<double>(),
                        detectMode(name)
                    ));
                }
            }
        }
        catch (const json::exception& e) {
            std::cerr << "[JsonAdapter] Parsing Error: " << e.what() << std::endl;
        }
        return results;
    }

    std::vector<Cargo> loadCargo(const std::string& filename) override {
        std::vector<Cargo> results;
        std::ifstream file(filename);
        if (!file.is_open()) return results;

        try {
            json data;
            file >> data;

            for (auto& item : data) {
                if (item.contains("type") && item["type"] == "cargo") {
                    results.emplace_back(
                        item.at("name").get<std::string>(),
                        item.at("weight").get<double>(),
                        item.at("cost").get<double>()
                    );
                }
            }
        }
        catch (const json::exception& e) {
            std::cerr << "[JsonAdapter] Parsing Error: " << e.what() << std::endl;
        }
        return results;
    }
};