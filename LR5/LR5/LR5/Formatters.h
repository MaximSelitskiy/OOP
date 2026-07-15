#pragma once
#include <vector>
#include <string>
#include "DeliveryInfo.h"
#include <nlohmann/json.hpp>
#include <pugixml.hpp>
class IDataFormatter {
public:
    virtual ~IDataFormatter() = default;
    virtual std::string format(const std::vector<DeliveryResult>& results) = 0;
};

class CsvFormatter : public IDataFormatter {
public:
    std::string format(const std::vector<DeliveryResult>& results) override {
        std::string out = "Transport;Price;Time\n";
        for (const auto& r : results) {
            out += r.transportName + ";" + std::to_string(r.totalPrice) + ";" +
                std::to_string(r.totalTime) + "\n";
        }
        return out;
    }
};

class JsonFormatter : public IDataFormatter {
public:
    std::string format(const std::vector<DeliveryResult>& results) override {
        std::string out = "[\n";
        for (size_t i = 0; i < results.size(); ++i) {
            out += "  {\n";
            out += "    \"transport\": \"" + results[i].transportName + "\",\n";
            out += "    \"price\": " + std::to_string(results[i].totalPrice) + ",\n";
            out += "    \"time\": " + std::to_string(results[i].totalTime) + "\n";
            out += "  }" + std::string(i == results.size() - 1 ? "" : ",") + "\n";
        }
        out += "]";
        return out;
    }
}; 
