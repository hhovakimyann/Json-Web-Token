#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "json.hpp"


using json = nlohmann::json;

std::string login(const std::string& username, const std::string& password);
int createSocketAndConnect();
std::string extractToken(const std::string& serverResponse);

#endif // CLIENT_HPP