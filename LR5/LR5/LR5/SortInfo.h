#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include "DeliveryInfo.h"

class IFilter {
public:
	virtual bool check(const DeliveryResult& res) = 0;
	virtual ~IFilter() = default;
};

class PriceFilter : public IFilter {
	double maxPrice;
public:
	PriceFilter(double max) : maxPrice(max) {}
	bool check(const DeliveryResult& res) override {
		return res.totalPrice <= maxPrice;
	}
};

class ISortStrategy {
public:
	virtual int compare(const DeliveryResult& a, const DeliveryResult& b) = 0;
	virtual ~ISortStrategy() = default;
};

class SortByName : public ISortStrategy {
public:
	int compare(const DeliveryResult& a, const DeliveryResult& b) override {
		if (a.transportName == b.transportName) {
			return 0;
		}
		return (a.transportName < b.transportName) ? -1 : 1;
	}
};

class SortByPrice : public ISortStrategy {
public:
	int compare(const DeliveryResult& a, const DeliveryResult& b) override {
		if (a.totalPrice == b.totalPrice) {
			return 0;
		}
		return (a.totalPrice < b.totalPrice) ? -1 : 1;
	}
};

class SortByTime : public ISortStrategy {
public:
	int compare(const DeliveryResult& a, const DeliveryResult& b) override {
		if (a.totalTime == b.totalTime) {
			return 0;
		}
		return (a.totalTime < b.totalTime) ? -1 : 1;
	}
};

class CombinedSorter {
	std::vector<ISortStrategy*> strategies;
public:
	void addStrategy(ISortStrategy* s) { strategies.push_back(s); }

	void process(std::vector<DeliveryResult>& results) {
		std::sort(results.begin(), results.end(), [this](const DeliveryResult& a, const DeliveryResult& b) {
			for (auto s : strategies) {
				int res = s->compare(a, b);
				if (res != 0) {
					return res < 0;
				}
			}
			return false;
			});
	}
};

class ResultManager {
public:
	static void filter(std::vector<DeliveryResult>& results, IFilter* f) {
		results.erase(std::remove_if(results.begin(), results.end(), [&](const DeliveryResult& r) {
			return !f->check(r);
			}), results.end());
	}
};