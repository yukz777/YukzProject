#include "auth.hpp"
// Ajuste este include se sua pasta do Curl estiver em outro lugar
#include "Curl/curl.h" 
#include <windows.h>
#include <iostream>
#include <vector>

// Bibliotecas do Windows necessárias para conexão
#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "wldap32.lib") 
#pragma comment(lib, "crypt32.lib")

// --- CORREÇÃO DO ERRO LNK2001 (g_Api) ---
// Isso cria a variável global que o ui.cpp está procurando
NashAuth g_Api;
// ----------------------------------------

// Construtor
NashAuth::NashAuth() {
    // Mude para o endereço do seu site quando subir para a VPS.
    // Para testes locais, mantenha localhost.
    this->api_url = "https://localhost:7050/api/v1";
}

// Callback para escrever a resposta do CURL em uma string
size_t NashAuth::WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// Função para pegar o HWID (Identificador único do PC)
std::string NashAuth::GetHWID() {
    char volumeName[MAX_PATH + 1] = { 0 };
    char fileSystemName[MAX_PATH + 1] = { 0 };
    DWORD serialNumber = 0;
    DWORD maxComponentLen = 0;
    DWORD fileSystemFlags = 0;

    if (GetVolumeInformationA("C:\\", volumeName, ARRAYSIZE(volumeName), &serialNumber, &maxComponentLen, &fileSystemFlags, fileSystemName, ARRAYSIZE(fileSystemName))) {
        char computerName[MAX_COMPUTERNAME_LENGTH + 1];
        DWORD size = sizeof(computerName);
        GetComputerNameA(computerName, &size);

        char hwid[1024];
        sprintf_s(hwid, "%lu-%s", serialNumber, computerName);
        return std::string(hwid);
    }
    return "UNKNOWN-HWID";
}

// Analisador de JSON manual (simples)
std::string NashAuth::ParseJsonValue(std::string json, std::string key) {
    std::string search = "\"" + key + "\":";
    size_t pos = json.find(search);
    if (pos == std::string::npos) {
        // Tenta com inicial maiúscula se falhar
        std::string keyCap = key;
        if (!keyCap.empty()) keyCap[0] = toupper(keyCap[0]);
        search = "\"" + keyCap + "\":";
        pos = json.find(search);
        if (pos == std::string::npos) return "";
    }

    pos += search.length();
    while (pos < json.length() && (json[pos] == ' ' || json[pos] == '"')) pos++;
    size_t end = pos;
    while (end < json.length() && json[end] != '"' && json[end] != ',' && json[end] != '}') end++;

    return json.substr(pos, end - pos);
}

// --- IMPLEMENTAÇÃO DAS FUNÇÕES QUE ESTAVAM FALTANDO (LNK2001) ---

std::string NashAuth::setup() {
    // Pode colocar verificações anti-debug aqui no futuro
    return "success";
}

bool NashAuth::is_session_initialized() {
    return !session_token.empty();
}

std::string NashAuth::Login(std::string username, std::string keyAsPassword) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl = curl_easy_init();
    if (curl) {
        std::string url = api_url + "/authenticate";
        std::string hwid = GetHWID();

        // Monta o JSON: {"Key": "...", "Hwid": "...", "Version": "1.0.0"}
        std::string json_payload = "{\"Key\": \"" + keyAsPassword + "\", \"Hwid\": \"" + hwid + "\", \"Version\": \"1.0.0\"}";

        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: application/json");

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_payload.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

        // DESLIGA VERIFICAÇÃO SSL APENAS PARA LOCALHOST
        // (Remova estas duas linhas quando colocar o site no ar com HTTPS real)
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);

        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK) {
            return "Erro de Conexao (CURL)";
        }

        // Verifica resposta
        if (readBuffer.find("\"success\":true") != std::string::npos || readBuffer.find("\"Success\":true") != std::string::npos) {
            response.success = true;
            response.token = ParseJsonValue(readBuffer, "token");
            response.message = "Autenticado.";
            session_token = response.token;
            return "success";
        }
        else {
            response.success = false;
            std::string msg = ParseJsonValue(readBuffer, "message");
            if (msg.empty()) msg = "Key invalida ou erro desconhecido";
            return msg;
        }
    }
    return "Falha ao iniciar CURL";
}

std::string NashAuth::Register_key(std::string username, std::string password, std::string key) {
    // Esta função existe para satisfazer o linker, mas não é usada neste modelo de Key
    return "Registro desativado.";
}