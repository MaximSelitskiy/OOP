#pragma once
#include <fstream>
#include <vector>
#include <string>
#include "Transport.h"
#include "Cargo.h"
#include "DataLoader.h"

class ConfigLoader {
private:
	IDataAdapter* adapter;

public:
	std::vector<Cargo> availableCargo;
	std::vector<Transport*> availableTransport;

	ConfigLoader(IDataAdapter* a) : adapter(a) {}

	void load(const std::string& filename) {
		if (!adapter) {
			std::cerr << "Error: No adapter specified.\n";
			return;
		}
		availableTransport = adapter->loadTransports(filename);
		availableCargo = adapter->loadCargo(filename);
	}

	~ConfigLoader() {
		for (auto t : availableTransport)
		{
			delete t;
		}
	}
};