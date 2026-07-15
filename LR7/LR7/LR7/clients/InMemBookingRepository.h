#pragma once
#include "../interfaces/IBookingRepository.h"
#include <mutex>

namespace Coworking::Clients {

    class InMemBookingRepository : public Coworking::Controllers::IBookingRepository {
    private:
        std::vector<Coworking::Models::Booking> bookings;
        std::vector<Coworking::Models::Zone> zones;
        uint64_t nextBookingId = 1;
        std::mutex repositoryMutex;

    public:
        InMemBookingRepository() {
            zones.push_back(Coworking::Models::Zone{ 1, "Open Space Place A", "Working place next to window", Coworking::Models::ZoneType::Workplace, 250.0 });
            zones.push_back(Coworking::Models::Zone{ 2, "Meeting Room 1", "Talking room", Coworking::Models::ZoneType::MeetingRoom, 600.0 });
            zones.push_back(Coworking::Models::Zone{ 3, "VIP Office", "Quiet room", Coworking::Models::ZoneType::PrivateOffice, 1200.0 });
        }

        std::vector<Coworking::Models::Booking> GetBookingByZone(uint64_t zoneId) override {
            std::lock_guard<std::mutex> lock(repositoryMutex);
            std::vector<Coworking::Models::Booking> result;

            for (const auto& booking : bookings) {
                if (booking.zoneId == zoneId) {
                    result.push_back(booking);
                }
            }
            return result;
        }

        std::optional<Coworking::Models::Zone> GetZoneById(uint64_t zoneId) override {
            std::lock_guard<std::mutex> lock(repositoryMutex);

            for (const auto& zone : zones) {
                if (zone.id == zoneId) {
                    return zone;
                }
            }
            return std::nullopt;
        }
        std::vector<Models::Booking> GetByZoneId(uint64_t zoneId) override {
            std::lock_guard<std::mutex> lock(repositoryMutex);
            std::vector<Models::Booking> result;
            for (const auto& b : bookings) {
                if (b.zoneId == zoneId) {
                    result.push_back(b);
                }
            }
            return result;
        }
        void SaveBooking(const Models::Booking& booking) override {
            std::lock_guard<std::mutex> lock(repositoryMutex);
            bookings.push_back(booking);
        }
    };

} 