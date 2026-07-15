#pragma once
#include <string>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace Coworking::Shared::Responses {

    struct Status {
        uint16_t code;
        std::string message;

        static Status create(uint16_t code, std::string message) {
            return { code, std::move(message) };
        }
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Status, code, message)

} 