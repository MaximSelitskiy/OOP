#pragma once
#include <vector>
#include "DeliveryInfo.h"
#include "Transport.h"
class LogisticsFactory {
public:
	virtual Transport* getTransport(const std::vector<Transport*>& available) = 0;
	virtual ~LogisticsFactory() = default;
};

class LandLogisticsFactory : public LogisticsFactory {
public:
	Transport* getTransport(const std::vector<Transport*>& available) override {
		for (auto t : available) {
			if (t->mode == DeliveryMode::LAND) {
				return t;
			}
		}
		return nullptr;
	}
};

class WaterLogisticsFactory : public LogisticsFactory {
public:
	Transport* getTransport(const std::vector<Transport*>& available) override {
		for (auto t : available)
		{
			if (t->mode == DeliveryMode::WATER) {
				return t;
			}
		}
		return nullptr;
	}
};

class AirLogisticsFactory : public LogisticsFactory {
public:
	Transport* getTransport(const std::vector<Transport*>& available) override {
		for (auto t : available) {
			if (t->mode == DeliveryMode::AIR) {
				return t;
			}
		}
		return nullptr;
	}
};