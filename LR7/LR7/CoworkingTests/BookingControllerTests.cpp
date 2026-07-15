#include "gtest/gtest.h"
#include <memory>

#include "interfaces/IBookingRepository.h"
#include "clients/InMemBookingRepository.h"
#include "controllers/BookingController.h"

using namespace Coworking::Controllers;
using namespace Coworking::Clients;
using namespace Coworking::Models;

class BookingControllerTest : public ::testing::Test {
protected:
    std::shared_ptr<InMemBookingRepository> repository;
    std::shared_ptr<BookingController> controller;

    void SetUp() override {
        repository = std::make_shared<InMemBookingRepository>();
        controller = std::make_shared<BookingController>(repository);
    }
};

TEST_F(BookingControllerTest, CreateBooking_ThrowsIfTimeInvalid) {
    EXPECT_THROW({
        controller->CreateBooking(1, 1, 2000, 1000); 
        }, std::invalid_argument);
}

TEST_F(BookingControllerTest, CreateBooking_ThrowsIfZoneNotFound) {
    EXPECT_THROW({
        controller->CreateBooking(1, 999, 1000, 2000); 
        }, std::invalid_argument);
}

TEST_F(BookingControllerTest, CreateBooking_ThrowsIfIntervalOverlaps) {
    uint64_t zoneId = 1;

    controller->CreateBooking(10, zoneId, 10000, 17200);
    EXPECT_THROW({
        controller->CreateBooking(11, zoneId, 13600, 20800);
        }, std::invalid_argument);
}

TEST_F(BookingControllerTest, CreateBooking_SuccessAndCalculatesPrice) {
    uint64_t zoneId = 2; 
    long long startTime = 10000;
    long long endTime = 17200; 

    auto booking = controller->CreateBooking(42, zoneId, startTime, endTime);

    EXPECT_GE(booking.id, 100000);
    EXPECT_LE(booking.id, 999999);
    EXPECT_EQ(booking.userId, 42);
    EXPECT_EQ(booking.zoneId, zoneId);
    EXPECT_DOUBLE_EQ(booking.totalPrice, 1200.0);
}
TEST_F(BookingControllerTest, CreateBooking_ThrowsOnZoneMismatch) {
    EXPECT_THROW(controller->CreateBooking(1, 99999, 1000, 2000), std::invalid_argument);
}

TEST_F(BookingControllerTest, CreateBooking_ThrowsOnTimeOverlap) {
    uint64_t zoneId = 1;
    controller->CreateBooking(1, zoneId, 1000, 2000);
    EXPECT_THROW(controller->CreateBooking(2, zoneId, 1500, 2500), std::invalid_argument);
}