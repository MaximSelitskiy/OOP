#pragma once
#include "../interfaces/IUserRepository.h"
#include <vector>
#include <mutex>

namespace Coworking::Clients {
    class InMemUserRepository : public IUserRepository {
    private:
        std::vector<Models::User> users;
        int nextId = 1;
        std::mutex mtx;

    public:
        Models::User Create(const std::string& username, const std::string& password, const std::string& role) override {
            std::lock_guard<std::mutex> lock(mtx);
            Models::User newUser{ nextId++, username, password, role };
            users.push_back(newUser);
            return newUser;
        }

        std::optional<Models::User> GetByUsername(const std::string& username) override {
            std::lock_guard<std::mutex> lock(mtx);
            for (const auto& user : users) {
                if (user.username == username) {
                    return user;
                }
            }
            return std::nullopt;
        }
    };
}