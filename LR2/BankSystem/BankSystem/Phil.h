#pragma once
#include <iostream>
#include <string>
#include "Struct.h"

struct Phil : public Unity {
	void Andrey() override{
		std::cout << "hohli";
	}
};