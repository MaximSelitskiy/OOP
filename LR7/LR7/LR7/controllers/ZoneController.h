#pragma once
#include <memory>
#include <stdexcept>
#include "../interfaces/IZoneRepository.h"

namespace Coworking::Controllers {
    class ZoneController {
    private:
        std::shared_ptr<Clients::IZoneRepository> repository;

    public:
        ZoneController(std::shared_ptr<Clients::IZoneRepository> repo) : repository(repo) {}

        std::vector<Models::Zone> GetAvailableZones() {
            return repository->GetAll();
        }

        Models::Zone AddZone(const std::string& name, const std::string& description, Models::ZoneType type, double baseHourlyRate) {
            if (name.empty()) {
                throw std::invalid_argument("Название зоны не может быть пустым");
            }
            if (baseHourlyRate <= 0) {
                throw std::invalid_argument("Базовая ставка должна быть больше нуля");
            }
            auto existingZone = repository->GetByName(name);
            if (existingZone.has_value()) {
                throw std::invalid_argument("Зона с таким названием уже существует");
            }
            return repository->Create(name, description, type, baseHourlyRate);
        }

        double CalculateTariff(int zoneId, long long startTime, long long endTime) {
            if (endTime <= startTime) {
                throw std::invalid_argument("Время окончания должно быть строго больше времени начала");
            }

            auto zone = repository->GetById(zoneId);
            if (!zone.has_value()) {
                throw std::invalid_argument("Указанная зона не найдена");
            }

            double durationHours = static_cast<double>(endTime - startTime) / 3600.0;
            return durationHours * zone->baseHourlyRate;
        }
    };
}