#pragma once
#include <string>
#include <nlohmann/json.hpp>

namespace Coworking::Models {

    enum class ZoneType {
        Workplace,
        MeetingRoom,
        PrivateOffice
    };

    struct Zone {
        uint64_t id;
        std::string name;
        std::string description;
        ZoneType type;
        double baseHourlyRate;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Zone, id, name, description, type, baseHourlyRate)

} 