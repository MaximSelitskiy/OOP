#pragma once
#include <cstdint>
#include <nlohmann/json.hpp>

namespace Coworking::Models {

    struct Booking {
        uint64_t id;
        uint64_t zoneId;
        uint64_t userId;
        int64_t startTimeEpoch;
        int64_t endTimeEpoch;
        double totalPrice;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Booking, id, zoneId, userId, startTimeEpoch, endTimeEpoch, totalPrice)

} 