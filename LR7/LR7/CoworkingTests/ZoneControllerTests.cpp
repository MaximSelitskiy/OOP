#include "gtest/gtest.h"
#include <memory>

#include "interfaces/IZoneRepository.h"
#include "clients/InMemZoneRepository.h"
#include "controllers/ZoneController.h"

using namespace Coworking::Controllers;
using namespace Coworking::Clients;
using namespace Coworking::Models;

class ZoneControllerTest : public ::testing::Test {
protected:
    std::shared_ptr<InMemZoneRepository> repository;
    std::shared_ptr<ZoneController> controller;

    void SetUp() override {
        repository = std::make_shared<InMemZoneRepository>();
        controller = std::make_shared<ZoneController>(repository);
    }
};

TEST_F(ZoneControllerTest, GetAvailableZones_ReturnsData) {
    auto zones = controller->GetAvailableZones();
    EXPECT_FALSE(zones.empty());
}

TEST_F(ZoneControllerTest, AddZone_ThrowsOnInvalidInputs) {
    EXPECT_THROW(controller->AddZone("", "Desc", ZoneType::Workplace, 100), std::invalid_argument);
    EXPECT_THROW(controller->AddZone("Name", "Desc", ZoneType::Workplace, -10), std::invalid_argument);
}

TEST_F(ZoneControllerTest, AddZone_ThrowsIfDuplicateName) {
    EXPECT_THROW(controller->AddZone("Open Space Desk A-1", "Desc", ZoneType::Workplace, 100), std::invalid_argument);
}

TEST_F(ZoneControllerTest, AddZone_Success) {
    auto zone = controller->AddZone("New Unique Room", "Desc", ZoneType::MeetingRoom, 300);
    EXPECT_EQ(zone.name, "New Unique Room");
    EXPECT_DOUBLE_EQ(zone.baseHourlyRate, 300.0);
}

TEST_F(ZoneControllerTest, CalculateTariff_ThrowsOnInvalidData) {
    EXPECT_THROW(controller->CalculateTariff(1, 5000, 1000), std::invalid_argument);
    EXPECT_THROW(controller->CalculateTariff(999, 1000, 5000), std::invalid_argument); 
}

TEST_F(ZoneControllerTest, CalculateTariff_Success) {
    double tariff = controller->CalculateTariff(2, 10000, 15400);
    EXPECT_DOUBLE_EQ(tariff, 750.0);
}