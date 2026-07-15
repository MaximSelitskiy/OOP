#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <map>
#include <memory>
#include <format>
#include "infrastructure.h"

// =========================================================
// Файл: processor.h
// Описание: Основная бизнес-логика.
// =========================================================

class IDiscountStrategy {
public:
	virtual ~IDiscountStrategy() = default;
	virtual double ApplyDiscount(double price) const = 0;
};

class GoldCard : public IDiscountStrategy {
public:
	double ApplyDiscount(double price) const override {
		return price * 0.85;
	}
};

class SilverCard : public IDiscountStrategy {
public:
	double ApplyDiscount(double price) const override {
		return price * 0.90;
	}
};

class NewbieCard : public IDiscountStrategy {
public:
	double ApplyDiscount(double price) const override {
		return price;
	}
};

class IPriceCalculator {
public:
	virtual ~IPriceCalculator() = default;
	virtual double Calculate(double baseTotal) const = 0;
};

// Только для специальной валидации
class IOrderValidator {
public:
	virtual ~IOrderValidator() = default;
	virtual void Validate(const Order& order) const = 0;
};

class StandardStrategy : public IPriceCalculator {
public:
	double Calculate(double baseTotal)const override {
		return baseTotal * 1.2;
	}
};
class PremiumStrategy : public IPriceCalculator {
public:
	double Calculate(double baseTotal)const override {
		return (baseTotal * 0.9) * 1.2;
	}
};
class BudgetStrategy : public IPriceCalculator, IOrderValidator {
public:
	void Validate(const Order& order) const override {
		if (order.Items.size() > 3)
			throw std::runtime_error("Budget orders cannot have more than 3 items");
	}
	double Calculate(double baseTotal)const override {
		return baseTotal;
	}
};
class InternationalStrategy : public IPriceCalculator, IOrderValidator {
public:
	void Validate(const Order& order) const override {
		if (order.Destination.City == "Nowhere")
			throw std::runtime_error("cannot ship to Nowhere");
	}
	double Calculate(double baseTotal) const override {
		return baseTotal * 1.5;
	}
};

class OrderProcessor {
	IOrderRepository& repo;
	INotificationService& mailer;
	std::map<std::string, std::shared_ptr<IPriceCalculator>> strategies;
	std::map<std::string, std::shared_ptr<IDiscountStrategy>> discountStrategies;

public:
	OrderProcessor(IOrderRepository& r, INotificationService& m)
		: repo(r), mailer(m) {
		strategies["Standard"] = std::make_shared<StandardStrategy>();
		strategies["Premium"] = std::make_shared<PremiumStrategy>();
		strategies["International"] = std::make_shared<InternationalStrategy>();

		discountStrategies["Gold"] = std::make_shared<GoldCard>();
		discountStrategies["Silver"] = std::make_shared<SilverCard>();
		discountStrategies["Newbie"] = std::make_shared<NewbieCard>();
	}

	void Process(Order order) {
		try {
			if (order.Items.empty()) {
				throw std::runtime_error("Order is empty");
			}

			auto it = strategies.find(order.Type);
			if (it == strategies.end()) {
				throw std::runtime_error("Unknown order type");
			}

			auto calc = it->second;

			auto validator = std::dynamic_pointer_cast<IOrderValidator>(calc);
			if (validator) {
				validator->Validate(order);
			}


			double baseTotal = 0;
			for (const auto& item : order.Items) {
				baseTotal += item.Price;
			}

			double finalTotal = calc->Calculate(baseTotal);
			if (!order.DiscountCard.empty() && discountStrategies.count(order.DiscountCard)) {
				finalTotal = discountStrategies[order.DiscountCard]->ApplyDiscount(finalTotal);
			}
			repo.Save(order, finalTotal);

			std::string body = std::format("Confirmed! ID: {}. Total: {:.2f}", order.ID, finalTotal);
			mailer.Send(order.ClientEmail, "Success", body);

		}
		catch (const std::exception& e) {
			std::cerr << "[Process Error] " << e.what() << std::endl;
		}
	}
};

