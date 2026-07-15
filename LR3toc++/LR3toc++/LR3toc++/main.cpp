#include <chrono>
#include <ctime>
#include <string>
#include <iostream>
int  main() {
	auto now = std::chrono::system_clock::now();
	auto local_now = std::chrono::zoned_time{ std::chrono::current_zone(), now };
	std::string time_str = std::format("{:%Y-%m-%dT%H:%M:%S}", local_now);

	std::cout << time_str;
}