#include "../includes/server.hpp"
#include <iostream>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(serverFd, (sockaddr*)&addr, sizeof(addr));
    listen(serverFd, 5);

    std::cout << "Server listening on port 8080\n";

    while (true) {
        int client = accept(serverFd, nullptr, nullptr);
        handleClient(client);
    }
}
