#pragma once

#include <functional>
#include <string>

class WebSocketServer {
public:
    void start(std::function<std::string()> callback);
};
