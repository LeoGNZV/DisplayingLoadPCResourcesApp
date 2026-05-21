#pragma once

#include "metrics.hpp"

class SystemReader {
public:
    SystemSnapshot readSnapshot();

private:
    CpuInfo readCpu();
    MemoryInfo readMemory();
    NetworkInfo readNetwork();
    std::vector<ProcessInfo> readProcesses();
};
