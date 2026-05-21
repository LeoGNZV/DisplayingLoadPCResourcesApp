#include "websocket_server.hpp"

#include "crow/app.h"
#include "crow/websocket.h"

#include <algorithm>
#include <chrono>
#include <mutex>
#include <thread>
#include <vector>

void WebSocketServer::start(
    std::function<std::string()> callback
) {
    crow::SimpleApp app;

    std::vector<crow::websocket::connection*> clients;
    std::mutex clientsMutex;

    CROW_ROUTE(app, "/")
    ([]() {
        return "Linux Monitor Backend";
    });

    CROW_WEBSOCKET_ROUTE(app, "/ws")

    .onopen([&](
        crow::websocket::connection& conn
    ) {

        std::lock_guard<std::mutex> lock(
            clientsMutex
        );

        clients.push_back(&conn);
    })

    .onclose([&](
        crow::websocket::connection& conn,
        const std::string&,
        uint16_t
    ) {

        std::lock_guard<std::mutex> lock(
            clientsMutex
        );

        clients.erase(
            std::remove(
                clients.begin(),
                clients.end(),
                &conn
            ),
            clients.end()
        );
    });

    std::thread([&]() {

        while (true) {

            std::this_thread::sleep_for(
                std::chrono::seconds(1)
            );

            std::string payload =
                callback();

            std::lock_guard<std::mutex> lock(
                clientsMutex
            );

            for (auto* client : clients) {

                try {
                    client->send_text(payload);
                }
                catch (...) {
                }
            }
        }

    }).detach();

    app.port(8080)
       .multithreaded()
       .run();
}
