#include "../includes/client.hpp"

int createSocketAndConnect() {
    int socketID = socket(AF_INET, SOCK_STREAM, 0);
    if (socketID < 0) {
        std::cerr << "Socket creation failed" << std::endl;
        return -1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);

    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) <= 0) {
        std::cerr << "Invalid address" << std::endl;
        close(socketID);
        return -1;
    }

    if (connect(socketID, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Connection failed" << std::endl;
        close(socketID);
        return -1;
    }

    return socketID;
}

std::string login(const std::string& username, const std::string& password) {
    int socketID = createSocketAndConnect();
    if (socketID < 0) {
        return "";
    }

    json creds;
    creds["username"] = username;
    creds["password"] = password;

    std::string loginMsg = "LOGIN " + creds.dump() + "\n";
    
    if (send(socketID, loginMsg.c_str(), loginMsg.size(), 0) < 0) {
        std::cerr << "Send failed" << std::endl;
        close(socketID);
        return "";
    }

    char buffer[2048];
    int bytes = read(socketID, buffer, sizeof(buffer) - 1);
    if (bytes <= 0) {
        std::cerr << "Read failed" << std::endl;
        close(socketID);
        return "";
    }
    
    buffer[bytes] = '\0';
    std::string answer{buffer};
    close(socketID);

    return extractToken(answer);
}

std::string extractToken(const std::string& serverResponse) {
    if (serverResponse.find("TOKEN ") == 0) {
        std::string token = serverResponse.substr(6);
        if (!token.empty() && token.back() == '\n') {
            token.pop_back();
        }
        return token;
    }
    return "";
}