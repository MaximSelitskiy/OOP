#include "crow.h"
#include "crow/middlewares/cors.h" 
#include <nlohmann/json.hpp>
#include <cstdlib>
#include <ctime>
#include "../controllers/BookingController.h"
#include "../clients/InMemBookingRepository.h"
#include "../controllers/AuthController.h"
#include "../clients/InMemUserRepository.h"
#include "../controllers/ZoneController.h"
#include "../clients/InMemZoneRepository.h"
#include "../shared/responses/Status.h"
#include "../shared/responses/Success.h"
#include "BookingDto.h"
#include "AuthDto.h"

using json = nlohmann::json;
using namespace Coworking::Shared::Responses;

std::string GenerateRandomToken(int length = 32) {
    const std::string characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    std::string token;
    for (int i = 0; i < length; ++i) {
        token += characters[std::rand() % characters.length()];
    }
    return token;
}

bool IsAuthorized(const crow::request& req) {
    auto authHeader = req.get_header_value("Authorization");
    if (authHeader.empty()) {
        return false;
    }
    if (authHeader.substr(0, 7) != "Bearer ") {
        return false;
    }
    return true;
}

int main() {
    std::srand(std::time(nullptr));

    crow::App<crow::CORSHandler> app;
    auto& cors = app.get_middleware<crow::CORSHandler>();
    cors.global()
        .origin("*")
        .methods("GET"_method, "POST"_method, "OPTIONS"_method, "PUT"_method, "DELETE"_method)
        .headers("Content-Type", "Authorization", "X-Requested-With");

    auto bookingRepository = std::make_shared<Coworking::Clients::InMemBookingRepository>();
    auto userRepository = std::make_shared<Coworking::Clients::InMemUserRepository>();
    auto zoneRepository = std::make_shared<Coworking::Clients::InMemZoneRepository>();

    auto bookingController = std::make_shared<Coworking::Controllers::BookingController>(bookingRepository);
    auto authController = std::make_shared<Coworking::Controllers::AuthController>(userRepository);
    auto zoneController = std::make_shared<Coworking::Controllers::ZoneController>(zoneRepository);

    CROW_ROUTE(app, "/api/v1/auth/register").methods(crow::HTTPMethod::POST)(
        [&authController](const crow::request& req) {
            crow::response res;
            res.add_header("Content-Type", "application/json");
            try {
                auto body = json::parse(req.body);
                int userId = authController->Register(body["username"], body["password"]);
                res.code = 201;
                res.body = json(Status::create(201, "Пользователь успешно зарегистрирован. ID: " + std::to_string(userId))).dump();
            }
            catch (const std::exception& ex) {
                res.code = 400;
                res.body = json(Status::create(400, ex.what())).dump();
            }
            return res;
        });

    CROW_ROUTE(app, "/api/v1/auth/login").methods(crow::HTTPMethod::POST)(
        [&authController](const crow::request& req) {
            crow::response res;
            res.add_header("Content-Type", "application/json");
            try {
                auto body = json::parse(req.body);
                authController->Login(body["username"], body["password"]);
                res.code = 200;
                res.body = json({ {"code", 200}, {"message", "Успешный вход"}, {"token", "Bearer " + GenerateRandomToken()} }).dump();
            }
            catch (const std::exception& ex) {
                res.code = 401;
                res.body = json(Status::create(401, ex.what())).dump();
            }
            return res;
        });

    CROW_ROUTE(app, "/api/v1/bookings").methods(crow::HTTPMethod::POST)(
        [&bookingController](const crow::request& req) {
            crow::response res;
            res.add_header("Content-Type", "application/json");
            if (!IsAuthorized(req)) {
                res.code = 401;
                res.body = json(Status::create(401, "Пользователь не авторизован. Передайте токен в заголовок Authorization")).dump();
                return res;
            }

            try {
                auto body = json::parse(req.body).get<Coworking::Api::CreateBookingRequest>();
                auto newBooking = bookingController->CreateBooking(body.userId, body.zoneId, body.startTimeEpoch, body.endTimeEpoch);
                auto successResponse = Forecast::Shared::Responses::Success<Coworking::Models::Booking>::create(201, "Успешно забронировано", newBooking);
                res.code = 201;
                res.body = json(successResponse).dump();
            }
            catch (const std::exception& ex) {
                res.code = 400;
                res.body = json(Status::create(400, ex.what())).dump();
            }
            return res;
        });

    CROW_ROUTE(app, "/api/v1/zones").methods(crow::HTTPMethod::GET)(
        [&zoneController]() {
            crow::response res;
            res.add_header("Content-Type", "application/json");

            auto zones = zoneController->GetAvailableZones();
            json jsonZones = json::array();
            for (const auto& z : zones) {
                jsonZones.push_back({
                    {"id", z.id},
                    {"name", z.name},
                    {"description", z.description},
                    {"type", static_cast<int>(z.type)},
                    {"baseHourlyRate", z.baseHourlyRate}
                    });
            }

            res.code = 200;
            res.body = json({ {"code", 200}, {"message", "Список зон"}, {"data", jsonZones} }).dump();
            return res;
        });

    CROW_ROUTE(app, "/api/v1/tariffs/calculate").methods(crow::HTTPMethod::GET)(
        [&zoneController](const crow::request& req) {
            crow::response res;
            res.add_header("Content-Type", "application/json");
            try {
                if (!req.url_params.get("zoneId") || !req.url_params.get("startTime") || !req.url_params.get("endTime")) {
                    throw std::invalid_argument("Отсутствуют обязательные query-параметры: zoneId, startTime, endTime");
                }

                uint64_t zoneId = std::stoull(req.url_params.get("zoneId"));
                long long startTime = std::stoll(req.url_params.get("startTime"));
                long long endTime = std::stoll(req.url_params.get("endTime"));

                double price = zoneController->CalculateTariff(zoneId, startTime, endTime);

                res.code = 200;
                res.body = json({ {"code", 200}, {"message", "Расчет завершен"}, {"data", {{"calculatedPrice", price}}} }).dump();
            }
            catch (const std::exception& ex) {
                res.code = 400;
                res.body = json(Status::create(400, ex.what())).dump();
            }
            return res;
        });

    CROW_ROUTE(app, "/api/v1/admin/zones").methods(crow::HTTPMethod::POST)(
        [&zoneController](const crow::request& req) {
            crow::response res;
            res.add_header("Content-Type", "application/json");
            if(!IsAuthorized(req)) {
                res.code = 401;
                res.body = json(Status::create(401, "Пользователь не авторизован. Передайте токен в заголовок Authorization")).dump();
                return res;
            }

            try {
                auto body = json::parse(req.body);
                int typeInt = body["type"];
                Coworking::Models::ZoneType zoneType = static_cast<Coworking::Models::ZoneType>(typeInt);

                auto newZone = zoneController->AddZone(body["name"], body["description"], zoneType, body["baseHourlyRate"]);

                res.code = 201;
                res.body = json({
                    {"code", 201},
                    {"message", "Зона успешно добавлена администратором"},
                    {"data", {
                        {"id", newZone.id},
                        {"name", newZone.name},
                        {"description", newZone.description},
                        {"type", static_cast<int>(newZone.type)},
                        {"baseHourlyRate", newZone.baseHourlyRate}
                    }}
                    }).dump();
            }
            catch (const std::exception& ex) {
                res.code = 400;
                res.body = json(Status::create(400, ex.what())).dump();
            }
            return res;
        });

    CROW_ROUTE(app, "/swagger")([]() {
        crow::response res;
        res.set_static_file_info("static/index.html");
        return res;
        });

    CROW_ROUTE(app, "/swagger/v1/swagger.json")([]() {
        crow::response res;
        res.add_header("Content-Type", "application/json");
        res.set_static_file_info("static/openApi.json");
        return res;
        });

    std::cout << "Crow server running: Swagger: http://localhost:18081/swagger\n";

    app.port(18081).multithreaded().run();
}