#pragma once

#include <string>
#include "metrics.hpp"

class JsonSerializer {
public:
    static std::string serialize(const SystemSnapshot& snapshot);
};
