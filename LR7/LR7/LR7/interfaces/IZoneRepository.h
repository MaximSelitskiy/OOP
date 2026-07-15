#pragma once
#include <vector>
#include <optional>
#include <string>
#include "../models/Zone.h"

namespace Coworking::Clients {
    class IZoneRepository {
    public:
        virtual ~IZoneRepository() = default;
        virtual Models::Zone Create(const std::string& name, const std::string& description, Models::ZoneType type, double baseHourlyRate) = 0;
        virtual std::vector<Models::Zone> GetAll() = 0;
        virtual std::optional<Models::Zone> GetByName(const std::string& name) = 0;
        virtual std::optional<Models::Zone> GetById(uint64_t id) = 0;
    };
}