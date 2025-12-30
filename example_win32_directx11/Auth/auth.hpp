#pragma once // Garante que o arquivo só seja incluído uma vez
#include <string>
#include <vector>

// Definição da estrutura de resposta
struct AuthResponse {
    bool success;
    std::string message;
    std::string token;
};

class NashAuth {
private:
    std::string api_url;
    std::string session_token;

    // Funções internas (privadas)
    static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp);
    std::string GetHWID();
    std::string ParseJsonValue(std::string json, std::string key);

public:
    AuthResponse response;

    // Construtor
    NashAuth();

    // Métodos principais
    std::string setup();
    bool is_session_initialized();
    std::string Login(std::string username, std::string keyAsPassword);
    std::string Register_key(std::string username, std::string password, std::string key);
};

// Declaração externa para que você possa usar 'g_Api' em qualquer lugar
extern NashAuth g_Api;