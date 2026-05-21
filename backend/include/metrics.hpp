#pragma once

#include <string>
#include <vector>

struct CpuCore {
    float usage;
};

struct CpuInfo {
    float totalUsage;
    std::vector<CpuCore> cores;
};

struct MemoryInfo {
    long totalMb;
    long usedMb;
    long freeMb;
};

struct NetworkInfo {
    long rxKb;
    long txKb;
};

struct ProcessInfo {
    int pid;
    std::string name;
    float cpu;
    long memoryMb;
};

struct SystemSnapshot {
    CpuInfo cpu;
    MemoryInfo memory;
    NetworkInfo network;
    std::vector<ProcessInfo> processes;
};
