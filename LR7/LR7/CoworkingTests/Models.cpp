#include "gtest/gtest.h"
#include "models/Booking.h"
#include "models/User.h"
#include "models/Zone.h"

using namespace Coworking::Models;

TEST(ModelsCoverageTest, BookingStruct_InitializationAndCopy) {
    Booking b1;
    b1.id = 1;
    b1.userId = 10;
    b1.zoneId = 2;
    b1.startTimeEpoch = 100;
    b1.endTimeEpoch = 200;
    b1.totalPrice = 500.0;
    Booking b2 = b1;
    EXPECT_EQ(b2.id, 1);
    EXPECT_DOUBLE_EQ(b2.totalPrice, 500.0);
}

TEST(ModelsCoverageTest, ZoneStruct_InitializationAndCopy) {
    Zone z1{ 1, "Test Zone", "Test Desc", ZoneType::Workplace, 100.0 };
    Zone z2 = z1;
    EXPECT_EQ(z2.name, "Test Zone");
    EXPECT_DOUBLE_EQ(z2.baseHourlyRate, 100.0);
}

TEST(ModelsCoverageTest, UserStruct_InitializationAndCopy) {
    User u1{ 1, "test_login", "hash_pass", "user" };
    User u2 = u1;
    EXPECT_EQ(u2.username, "test_login");
    EXPECT_EQ(u2.passwordHash, "hash_pass");
}