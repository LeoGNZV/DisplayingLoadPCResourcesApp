#include "json_serializer.hpp"
#include "system_reader.hpp"
#include "websocket_server.hpp"

int main() {
    SystemReader reader;

    WebSocketServer server;

    server.start([&reader]() {
        auto snapshot = reader.readSnapshot();

        return JsonSerializer::serialize(snapshot);
    });

    return 0;
}
