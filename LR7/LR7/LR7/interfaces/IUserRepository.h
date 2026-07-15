#pragma once
#include <optional>
#include <string>
#include "../models/User.h"

namespace Coworking::Clients {
    class IUserRepository {
    public:
        virtual ~IUserRepository() = default;
        virtual Models::User Create(const std::string& username, const std::string& password, const std::string& role) = 0;
        virtual std::optional<Models::User> GetByUsername(const std::string& username) = 0;
    };
}