#include "json_serializer.hpp"

#include <sstream>

std::string JsonSerializer::serialize(const SystemSnapshot& snapshot) {
    std::stringstream json;

    json << "{";

    json << "\"cpu\":{";
    json << "\"totalUsage\":" << snapshot.cpu.totalUsage;  // Было "total", исправлено на "totalUsage"
    json << "},";

    json << "\"memory\":{";
    json << "\"used\":" << snapshot.memory.usedMb << ",";
    json << "\"total\":" << snapshot.memory.totalMb;
    json << "},";

    json << "\"network\":{";
    json << "\"rx\":" << snapshot.network.rxKb << ",";
    json << "\"tx\":" << snapshot.network.txKb;
    json << "},";

    json << "\"processes\":[";

    for (size_t i = 0; i < snapshot.processes.size(); ++i) {
        const auto& p = snapshot.processes[i];

        json << "{";
        json << "\"pid\":" << p.pid << ",";
        json << "\"name\":\"" << p.name << "\"";
        json << "}";

        if (i + 1 < snapshot.processes.size()) {
            json << ",";
        }
    }

    json << "]";

    json << "}";

    return json.str();
}
