#pragma once
#include "Main.h"
#include "Models.h"
#include "Staff.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <ctime>
#include <chrono>
#include <format>

class RandomSQLDatabase {
	std::string ConnectionString;
	static RandomSQLDatabase* NewMySQLDatabase() {//static потому что нам нужна привязка не к объекту, а к классу
		RandomSQLDatabase* randomDatabase = new RandomSQLDatabase();
		randomDatabase->ConnectionString = "random://root:password@localhost:228/shop";
		return randomDatabase;
	}

	bool SaveOrder(const Order& order, double total) {
		std::cout << "Connecting to RandomSQL at" << ConnectionString << "...";

		std::this_thread::sleep_for(std::chrono::milliseconds(500));
		std::ofstream file("orders_db.txt", std::ios::app);
		if (!file.is_open()) {
			return false;
		}
		//auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		auto now = std::chrono::system_clock::now();
		std::string time_str = std::format("{:%Y-%m-%dT%H:%M:%S}", now);

		std::cout << '[' << time_str << "] ID: " << order.ID << " | Type: " << order.Type << " | Total: " << total << "\n";

		file.close();

		std::vector<std::shared_ptr<WarehouseWorker>> workers;

		workers.push_back(std::make_shared<HumanManager>());
		workers.push_back(std::make_shared<RobotPacker>("RX-700"));

		ManageWarehouse(workers);

		std::cout << "Order saved successfully." << std::endl;
		return true;
	}

	class SmtpMailer {
		std::string Server;
		void SendHtmlEmail(std::string to, std::string subject, std::string body) {
			std::cout << ">> Connecting to SMTP server " << Server << " ...\n";
			std::cout << ">> Sending EMAIL to "
				<< to << "\nSubject : " << subject <<
				"\n   Body : " << body << "\n";
		}
	};
};