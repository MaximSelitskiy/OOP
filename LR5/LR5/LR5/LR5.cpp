#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include "Cargo.h"
#include "DeliveryInfo.h"
#include "Transport.h"
#include "Fabrics.h"	
#include "Loader.h"
#include "Decorators.h"
#include "SortInfo.h"
#include "DataLoader.h"
#include "JsonAdapter.h"
#include "CsvAdapter.h"
#include "XmlAdapter.h"
#include "Formatters.h"

int main() {
	int inputChoice;
	std::cout << "Choose file reading variant (1-CSV, 2-JSON, 3-XML): ";
	std::cin >> inputChoice;
	IDataAdapter* adapter = nullptr;
	std::string path;
	switch (inputChoice) {
	case 1: {
		path = "logistic.json";
		adapter = new JsonAdapter();
		break;
	}
	case 2: {
		path = "logistic.csv";
		adapter = new CsvAdapter();
		break;
	}
	case 3: {
		path = "logistic.xml";
		adapter = new XmlAdapter();
		break;
	}
	default: {
		std::cout << "Choice error!";
		return 1;
	}
	}

	ConfigLoader loader(adapter);
	loader.load(path);
	delete adapter;
	double distance = 500.0;
	int choice;
	std::cout << "Choose delivery variant (1-Land, 2-Water, 3-Air): ";
	std::cin >> choice;
	std::vector<Cargo> order = { loader.availableCargo[0], loader.availableCargo[1] };
	std::vector<DeliveryResult> results;
	if (choice == 0) {
		results = DeliveryService::calculateAll(order, loader.availableTransport, distance);
	}
	else {
		LogisticsFactory* factory = nullptr;
		switch (choice) {
		case 1: {
			factory = new LandLogisticsFactory();
			break;
		}
		case 2: {
			factory = new WaterLogisticsFactory();
			break;
		}
		case 3: {
			factory = new AirLogisticsFactory();
			break;
		}
		default: {
			std::cout << "Choice error!";
		}
		}

		if (factory) {
			Transport* transport = factory->getTransport(loader.availableTransport);
			if (transport) {
				results.push_back(DeliveryService::execute(order, transport, distance));
			}
			delete factory;
		}
	}
	if (results.empty()) {
		std::cout << "Calculation failed or no transport found.\n";
		return 1;
	}
	//============================================================================
	PriceFilter maxPrice(500000);
	ResultManager::filter(results, &maxPrice);
	CombinedSorter processor;
	SortByPrice priceStrategy;
	SortByTime timeStrategy;
	//processor.addStrategy(&priceStrategy);
	processor.addStrategy(&timeStrategy);
	processor.process(results);

	std::cout << "Choose output format (1-CSV, 2-JSON): ";
	int fmtChoice;
	std::cin >> fmtChoice;

	IDataFormatter* formatter = nullptr;
	std::string extension;

	if (fmtChoice == 2) {
		formatter = new JsonFormatter();
		extension = ".json";
	}
	else {
		formatter = new CsvFormatter();
		extension = ".csv";
	}
	std::string formattedData = formatter->format(results);
	IDataSaver* saver = new CompressionDecorator(
		new EncryptionDecorator(
			new FileSaver()
		)
	);

	std::string finalFile = "report" + extension;
	saver->save(formattedData, finalFile);

	delete saver;
	delete formatter;
	return 0;
}