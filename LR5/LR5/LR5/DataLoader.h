#pragma once
#include <vector>
#include <string>
#include "Transport.h"
#include "Cargo.h"

class IDataAdapter {
public:
    virtual ~IDataAdapter() = default;
    virtual std::vector<Transport*> loadTransports(const std::string& filename) = 0;
    virtual std::vector<Cargo> loadCargo(const std::string& filename) = 0;
};