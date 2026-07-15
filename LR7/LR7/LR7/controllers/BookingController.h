#pragma once
#include <memory>
#include <stdexcept>
#include <vector>
#include <cstdlib>
#include "../interfaces/IBookingRepository.h" 
#include "../models/Booking.h"

namespace Coworking::Controllers {
    class BookingController {
    private:
        std::shared_ptr<IBookingRepository> repository;

    public:
        BookingController(std::shared_ptr<IBookingRepository> repo) : repository(repo) {}

        Models::Booking CreateBooking(uint64_t userId, uint64_t zoneId, long long startTimeEpoch, long long endTimeEpoch) {
            if (endTimeEpoch <= startTimeEpoch) {
                throw std::invalid_argument("Время окончания должно быть больше времени начала");
            }
            auto zoneOpt = repository->GetZoneById(zoneId);
            if (!zoneOpt.has_value()) {
                throw std::invalid_argument("Указанная зона не найдена");
            }
            auto actualZone = zoneOpt.value();
            double hourlyRate = actualZone.baseHourlyRate;
            auto existingBookings = repository->GetByZoneId(zoneId);
            for (const auto& b : existingBookings) {
                if (startTimeEpoch < b.endTimeEpoch && b.startTimeEpoch < endTimeEpoch) {
                    throw std::invalid_argument("Данное рабочее место уже занято на указанный период времени");
                }
            }
            uint64_t generatedId = std::rand() % 900000 + 100000;
            double hours = static_cast<double>(endTimeEpoch - startTimeEpoch) / 3600.0;
            double calculatedPrice = hours * hourlyRate;
            Models::Booking newBooking;
            newBooking.id = generatedId;
            newBooking.zoneId = zoneId;
            newBooking.userId = userId;
            newBooking.startTimeEpoch = startTimeEpoch;
            newBooking.endTimeEpoch = endTimeEpoch;
            newBooking.totalPrice = calculatedPrice;

            repository->SaveBooking(newBooking);

            return newBooking;
        }
    };
}