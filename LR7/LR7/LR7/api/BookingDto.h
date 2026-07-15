#pragma once
#include <nlohmann/json.hpp>

namespace Coworking::Api {

    struct CreateBookingRequest {
        uint64_t userId;
        uint64_t zoneId;
        int64_t startTimeEpoch;
        int64_t endTimeEpoch;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CreateBookingRequest, userId, zoneId, startTimeEpoch, endTimeEpoch)

} 