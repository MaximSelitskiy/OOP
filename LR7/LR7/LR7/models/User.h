#pragma once
#include <string>

namespace Coworking::Models {
    struct User {
        int id;
        std::string username;
        std::string passwordHash; 
        std::string role;        
    };
}