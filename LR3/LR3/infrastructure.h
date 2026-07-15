#pragma once//Принцип единой ответственности и принцип открытости-закрытости
#include "models.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <ctime>
#include <chrono>
#include <set>
#include <format>

// =========================================================
// Файл: infrastructure.h
// Описание: Имитация работы с БД и внешними сервисами.
// =========================================================
// SmtpMailer - имитация почтового сервиса
// RandomSQLDatabase - имитация тяжелой базы данных
class Logger {
public:
	void Log(const std::string& message) const {
		std::cout << "[LOG] " << message << std::endl;
	}
};
class IOrderRepository {
public:
	virtual ~IOrderRepository() = default;
	virtual void Save(const Order& order, double total) const = 0;
};

class CachedOrderRepository : public IOrderRepository {
private:
	std::shared_ptr<IOrderRepository> realRepo; 
	mutable std::set<std::string> savedOrderIds;
public:
	explicit CachedOrderRepository(std::shared_ptr<IOrderRepository> repository)
		: realRepo(std::move(repository)) {
	}
	void Save(const Order& order, double total) const override {
		if (savedOrderIds.find(order.ID) != savedOrderIds.end()) {
			std::cout << "[CACHE] Order " << order.ID << " is already in cache. Skipping writing to DB" << std::endl;
			return;
		}

		realRepo->Save(order, total);

		savedOrderIds.insert(order.ID);
	}
};


class INotificationService {
public:
	virtual ~INotificationService() = default;
	virtual void Send(std::string to, std::string subject, std::string body) = 0;
};
class SmtpMailer : public INotificationService//Добавил интерфейс, если понадобится изменение системы отправки писем
{
	Logger logger;
public:
	std::string Server;
	explicit SmtpMailer(std::string server) : Server(std::move(server)) {}
	void Send(std::string to, std::string subject, std::string body) override
	{
		logger.Log("Connecting to SMTP server " + Server);
		std::cout << ">> Sending EMAIL to " << to << "\n   Subject: " << subject << "\n";
	}
};

class TelegrammMailer : public INotificationService//Добавил интерфейс, если понадобится изменение системы отправки писем
{
	Logger logger;
public:
	void Send(std::string to, std::string subject, std::string body) override
	{
		logger.Log("Connecting to Telegramm");
		std::cout << ">> Sending Telegramm message to " << to << "\n   Subject: " << subject << "\n";
	}
};

class EventLogService : public INotificationService {
	Logger logger;
public:
	void Send(std::string to, std::string subject, std::string body) override {
		logger.Log("EVENT: " + subject + " for " + to);
	}
};

class NotificationComposite : public INotificationService {
	std::vector<std::shared_ptr<INotificationService>> services;
public:
	void AddService(std::shared_ptr<INotificationService> service) {
		services.push_back(service);
	}

	void Send(std::string to, std::string subject, std::string body) override {
		for (auto& service : services) {
			service->Send(to, subject, body);
		}
	}
};

class TimeProvider {
public:
	static std::string GetCurrentTimestamp() {
		auto now = std::chrono::system_clock::now();
		auto local_now = std::chrono::zoned_time{ std::chrono::current_zone(), now };
		return std::format("{:%Y-%m-%dT%H:%M:%S}", local_now);
	}
};
class RandomSQLDatabase : public IOrderRepository {//Добавил наследование, если понадобится сменить БД
	std::string ConnectionString;
	Logger logger;
public:
	RandomSQLDatabase() : ConnectionString("random://root:password@localhost:228/shop") {}

	void Save(const Order& order, double total) const override {
		logger.Log("Connecting to SQL at " + ConnectionString);
		std::this_thread::sleep_for(std::chrono::milliseconds(500));//имитация задержки сети

		std::ofstream file("orders_db.txt", std::ios::app);
		if (!file.is_open()) {
			throw std::runtime_error("Could not open orders_db.txt!");
		}

		std::string time_str = TimeProvider::GetCurrentTimestamp();

		file << '[' << time_str << "] ID: " << order.ID
			<< " | Type: " << order.Type
			<< " | Total: " << total << "\n";

		file.close();
		logger.Log("Order " + order.ID + " saved to file.");
	}
};

