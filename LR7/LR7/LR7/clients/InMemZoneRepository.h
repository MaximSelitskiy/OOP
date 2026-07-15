#pragma once
#include "../interfaces/IZoneRepository.h"
#include <mutex>
#include <vector>
#include <optional>

namespace Coworking::Clients {
    class InMemZoneRepository : public IZoneRepository {
    private:
        std::vector<Models::Zone> zones;
        uint64_t nextId = 1;
        std::mutex mtx;

    public:
        InMemZoneRepository() {
            Create("Open Space Desk A-1", "Удобное рабочее место в общей зоне", Models::ZoneType::Workplace, 150.0);
            Create("Meeting Room VIP", "Переговорная комната с проектором и доской", Models::ZoneType::MeetingRoom, 500.0);
            Create("Private Office #3", "Изолированный офис для команды из 4 человек", Models::ZoneType::PrivateOffice, 1200.0);
        }

        Models::Zone Create(const std::string& name, const std::string& description, Models::ZoneType type, double baseHourlyRate) override {
            std::lock_guard<std::mutex> lock(mtx);
            Models::Zone newZone{ nextId++, name, description, type, baseHourlyRate };
            zones.push_back(newZone);
            return newZone;
        }

        std::vector<Models::Zone> GetAll() override {
            std::lock_guard<std::mutex> lock(mtx);
            return zones;
        }

        std::optional<Models::Zone> GetById(uint64_t id) override {
            std::lock_guard<std::mutex> lock(mtx);
            for (const auto& zone : zones) {
                if (zone.id == id) return zone;
            }
            return std::nullopt;
        }
        std::optional<Models::Zone> GetByName(const std::string& name) override {
            std::lock_guard<std::mutex> lock(mtx);
            for (const auto& zone : zones) {
                if (zone.name == name) {
                    return zone;
                }
            }
            return std::nullopt;
        }
    };
}