#include "../includes/client.hpp"

int main() {
    std::string token = login("armen", "password");
    
    if (!token.empty()) {
        std::cout << "Login successful! Token: " << token << std::endl;
    } else {
        std::cout << "Login failed!" << std::endl;
    }
    
    return 0;
}