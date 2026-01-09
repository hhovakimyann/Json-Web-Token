#include "../includes/server.hpp"

void handleClient(int socketId) {
    char buffer[2048];
    int bytes = read(socketId, buffer, sizeof(buffer) - 1);

    if (bytes <= 0) {
        close(socketId);
        return;
    }

    buffer[bytes] = '\0';
    std::string request(buffer);

    if (request.find("LOGIN ") != 0) {
        std::string msg = "INVALID COMMAND\n";
        send(socketId, msg.c_str(), msg.size(), 0);
        close(socketId);
        return;
    }

    try {
        auto body = json::parse(request.substr(6));

        if (!body.contains("username") || !body.contains("password")) {
            std::string msg = "MISSING FIELDS\n";
            send(socketId, msg.c_str(), msg.size(), 0);
        } else {
            std::string token = createJWT(body["username"]);
            std::string reply = "TOKEN " + token + "\n";
            send(socketId, reply.c_str(), reply.size(), 0);
        }
    } catch (...) {
        std::string msg = "INVALID JSON\n";
        send(socketId, msg.c_str(), msg.size(), 0);
    }

    close(socketId);
}

// ================= JWT =================

std::string createJWT(const std::string& username) {
    json header = {{"alg", "HS256"}, {"typ", "JWT"}};
    json payload = {
        {"sub", username},
        {"iat", std::time(nullptr)},
        {"exp", std::time(nullptr) + JWT_EXP_SECONDS}
    };

    std::string h = header.dump();
    std::string p = payload.dump();

    std::string hEnc = base64UrlEncode(
        reinterpret_cast<const unsigned char*>(h.data()), h.size());
    std::string pEnc = base64UrlEncode(
        reinterpret_cast<const unsigned char*>(p.data()), p.size());

    std::string signingInput = hEnc + "." + pEnc;
    std::string sig = signHS256(signingInput);

    return signingInput + "." + sig;
}

bool verifyJWT(const std::string& token) {
    size_t p1 = token.find('.');
    size_t p2 = token.rfind('.');

    if (p1 == std::string::npos || p2 == std::string::npos)
        return false;

    std::string headerEnc  = token.substr(0, p1);
    std::string payloadEnc = token.substr(p1 + 1, p2 - p1 - 1);
    std::string signature  = token.substr(p2 + 1);

    std::string signingInput = headerEnc + "." + payloadEnc;
    std::string expected = signHS256(signingInput);

    if (!secureCompare(expected, signature))
        return false;

    auto payload = json::parse(base64UrlDecode(payloadEnc));

    if (!payload.contains("exp"))
        return false;

    return std::time(nullptr) <= payload["exp"].get<long>();
}

// ================= Crypto =================

std::string signHS256(const std::string& data) {
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int len = 0;

    HMAC(
        EVP_sha256(),
        SECRET.data(), SECRET.size(),
        reinterpret_cast<const unsigned char*>(data.data()), data.size(),
        digest, &len
    );

    return base64UrlEncode(digest, len);
}

bool secureCompare(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    return CRYPTO_memcmp(a.data(), b.data(), a.size()) == 0;
}

// ================= Base64URL =================

std::string base64UrlEncode(const unsigned char* data, size_t len) {
    std::vector<unsigned char> out(4 * ((len + 2) / 3));
    int outLen = EVP_EncodeBlock(out.data(), data, len);

    std::string result(reinterpret_cast<char*>(out.data()), outLen);

    for (char& c : result) {
        if (c == '+') c = '-';
        else if (c == '/') c = '_';
    }

    result.erase(std::remove(result.begin(), result.end(), '='), result.end());
    return result;
}

std::string base64UrlDecode(const std::string& input) {
    std::string b64 = input;

    for (char& c : b64) {
        if (c == '-') c = '+';
        else if (c == '_') c = '/';
    }

    while (b64.size() % 4)
        b64 += '=';

    std::vector<unsigned char> out(b64.size());
    int len = EVP_DecodeBlock(out.data(),
                              reinterpret_cast<const unsigned char*>(b64.data()),
                              b64.size());

    return std::string(reinterpret_cast<char*>(out.data()), len);
}