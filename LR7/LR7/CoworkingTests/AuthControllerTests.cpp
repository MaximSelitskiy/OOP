#include "gtest/gtest.h"
#include <memory>

#include "interfaces/IUserRepository.h"
#include "clients/InMemUserRepository.h"
#include "controllers/AuthController.h"

using namespace Coworking::Controllers;
using namespace Coworking::Clients;

class AuthControllerTest : public ::testing::Test {
protected:
    std::shared_ptr<InMemUserRepository> repository;
    std::shared_ptr<AuthController> controller;

    void SetUp() override {
        repository = std::make_shared<InMemUserRepository>();
        controller = std::make_shared<AuthController>(repository);
    }
};

TEST_F(AuthControllerTest, Register_Success) {
    int newId = controller->Register("new_user", "password123");
    EXPECT_GT(newId, 0); 
}

TEST_F(AuthControllerTest, Register_ThrowsIfUserAlreadyExists) {
    controller->Register("existing_user", "pass");

    EXPECT_THROW({
        controller->Register("existing_user", "newpass");
        }, std::invalid_argument);
}

TEST_F(AuthControllerTest, Login_Success) {
    controller->Register("auth_user", "secure_pass");

    std::string token = controller->Login("auth_user", "secure_pass");
    EXPECT_TRUE(token.find("fake-jwt-token") != std::string::npos);
}

TEST_F(AuthControllerTest, Login_ThrowsIfInvalidCredentials) {
    controller->Register("real_user", "real_pass");
    EXPECT_THROW({
        controller->Login("real_user", "wrong_pass");
        }, std::invalid_argument);
    EXPECT_THROW({
        controller->Login("ghost_user", "real_pass");
        }, std::invalid_argument);
}