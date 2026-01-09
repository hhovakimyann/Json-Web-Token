#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <ctime>
#include <openssl/hmac.h>
#include <openssl/evp.h>
#include <openssl/crypto.h>
#include <unistd.h>
#include <algorithm>
#include <vector>
#include <arpa/inet.h>
#include "json.hpp"

using json = nlohmann::json;

const std::string SECRET = "!5Q-3N_l5U#@o00YE[(!MI9^z[eeuo=kh"; // We need to put secrev into the .env file 
constexpr int JWT_EXP_SECONDS = 3000;


void handleClient(int socketId);

std::string createJWT(const std::string& username);
bool verifyJWT(const std::string& token);

std::string base64UrlEncode(const unsigned char* data, size_t len);
std::string base64UrlDecode(const std::string& input);
std::string signHS256(const std::string& data);
bool secureCompare(const std::string& a, const std::string& b);

#endif // SERVER_HPP