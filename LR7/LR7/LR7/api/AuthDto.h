#pragma once
#include <string>
#include <nlohmann/json.hpp>
namespace Coworking::Api {
    struct RegisterRequest {
        std::string username;
        std::string password;
    };

    struct LoginRequest {
        std::string username;
        std::string password;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RegisterRequest, username, password)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LoginRequest,username,password)

}