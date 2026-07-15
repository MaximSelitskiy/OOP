#pragma once
#include <memory>
#include "../interfaces/IUserRepository.h"
#include "../shared/responses/Status.h"
#include "../api/AuthDto.h"

namespace Coworking::Controllers {
    class AuthController {
    private:
        std::shared_ptr<Clients::IUserRepository> repository;

    public:
        AuthController(std::shared_ptr<Clients::IUserRepository> repo) : repository(repo) {}

        int Register(const std::string& username, const std::string& password) {
            auto existing = repository->GetByUsername(username);
            if (existing.has_value()) {
                throw std::invalid_argument("Пользователь уже существует");
            }
            auto newUser = repository->Create(username, password, "user");
            return newUser.id;
        }

        std::string Login(const std::string& username, const std::string& password) {
            auto user = repository->GetByUsername(username);
            if (!user.has_value() || user->passwordHash != password) {
                throw std::invalid_argument("Неверный логин или пароль");
            }
            return "fake-jwt-token-for-user-" + std::to_string(user->id);
        }
    };
}