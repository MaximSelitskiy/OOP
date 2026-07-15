#pragma once
#include "../models/Booking.h"
#include "../models/Zone.h"
#include <vector>
#include <optional>
namespace Coworking::Controllers {
	class IBookingRepository {
	public:
		virtual ~IBookingRepository() = default;
		virtual std::vector<Coworking::Models::Booking> GetBookingByZone(uint64_t zone_id) = 0;
		virtual std::optional<Coworking::Models::Zone> GetZoneById(uint64_t zone_id) = 0;
		virtual std::vector<Models::Booking> GetByZoneId(uint64_t zoneId) = 0;
		virtual void SaveBooking(const Coworking::Models::Booking& booking) = 0;
	};
};