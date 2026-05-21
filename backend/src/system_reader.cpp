#include "system_reader.hpp"

#include <iostream>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <dirent.h>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

CpuInfo SystemReader::readCpu() {
    std::ifstream statFile("/proc/stat");
    
    std::string line;
    std::getline(statFile, line);
    
    std::istringstream ss(line);
    
    std::string cpu;
    long user = 0, nice = 0, system = 0, idle = 0;
    
    ss >> cpu >> user >> nice >> system >> idle;
    
    long total = user + nice + system + idle;
    long active = total - idle;
    
    float usage = 0.0f;
    if (total > 0) {
        usage = static_cast<float>(active) / static_cast<float>(total) * 100.0f;
    }
    
    CpuInfo info;
    info.totalUsage = usage;

    for (int i = 0; i < 4; ++i) {
        info.cores.push_back({usage});
    }

    return info;
}

MemoryInfo SystemReader::readMemory() {
    std::ifstream memFile("/proc/meminfo");

    std::string key;
    long value = 0;
    std::string unit;

    long total = 0;
    long available = 0;

    while (memFile >> key >> value >> unit) {
        if (key == "MemTotal:") {
            total = value;
        }

        if (key == "MemAvailable:") {
            available = value;
        }
    }

    MemoryInfo mem;

    mem.totalMb = total / 1024;
    mem.freeMb = available / 1024;
    mem.usedMb = mem.totalMb - mem.freeMb;

    return mem;
}

NetworkInfo SystemReader::readNetwork() {
    std::ifstream netFile("/proc/net/dev");

    std::string line;

    for (int i = 0; i < 2; ++i) {
        std::getline(netFile, line);
    }

    long rx = 0;
    long tx = 0;

    while (std::getline(netFile, line)) {
        std::replace(line.begin(), line.end(), ':', ' ');

        std::stringstream ss(line);

        std::string iface;

        long ifaceRx = 0;
        long ifaceTx = 0;

        ss >> iface >> ifaceRx;

        for (int i = 0; i < 7; ++i) {
            long tmp;
            ss >> tmp;
        }

        ss >> ifaceTx;

        rx += ifaceRx;
        tx += ifaceTx;
    }

    NetworkInfo net;

    net.rxKb = rx / 1024;
    net.txKb = tx / 1024;

    return net;
}

std::vector<ProcessInfo> SystemReader::readProcesses() {
    std::vector<ProcessInfo> result;

    DIR* dir = opendir("/proc");

    if (!dir) {
        return result;
    }

    struct dirent* entry;

    while ((entry = readdir(dir)) != nullptr) {
        if (!std::isdigit(entry->d_name[0])) {
            continue;
        }

        int pid = std::atoi(entry->d_name);

        std::string path =
            std::string("/proc/") +
            entry->d_name +
            "/comm";

        std::ifstream nameFile(path);

        if (!nameFile.is_open()) {
            continue;
        }

        std::string processName;
        std::getline(nameFile, processName);

        ProcessInfo process;

        process.pid = pid;
        process.name = processName;
        process.cpu = 0.0f;
        process.memoryMb = 0;

        result.push_back(process);

        if (result.size() >= 30) {
            break;
        }
    }

    closedir(dir);

    return result;
}

SystemSnapshot SystemReader::readSnapshot() {
    SystemSnapshot snapshot;

    snapshot.cpu = readCpu();
    snapshot.memory = readMemory();
    snapshot.network = readNetwork();
    snapshot.processes = readProcesses();

    return snapshot;
}
