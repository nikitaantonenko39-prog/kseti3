// HTTP Client using TCP sockets
// filepath: http_client.cpp

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <vector>

#pragma comment(lib, "ws2_32.lib")

#define BUFFER_SIZE 8192

// Function to send HTTP GET request
std::string sendHttpGetRequest(const std::string& host, const std::string& path) {
    WSADATA wsaData;
    SOCKET connectSocket = INVALID_SOCKET;
    addrinfo *resultAddr = NULL, *ptr = NULL, hints;
    std::string response;
    int result;

    // Initialize Winsock
    result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "WSAStartup failed: " << result << std::endl;
        return "";
    }

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    // Resolve host
    result = getaddrinfo(host.c_str(), "80", &hints, &resultAddr);
    if (result != 0) {
        std::cerr << "getaddrinfo failed: " << result << std::endl;
        WSACleanup();
        return "";
    }

    // Try to connect to the first result
    for (ptr = resultAddr; ptr != NULL; ptr = ptr->ai_next) {
        connectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
        if (connectSocket == INVALID_SOCKET) {
            std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
            continue;
        }

        result = connect(connectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);
        if (result == SOCKET_ERROR) {
            closesocket(connectSocket);
            connectSocket = INVALID_SOCKET;
            continue;
        }
        break;
    }

    freeaddrinfo(resultAddr);

    if (connectSocket == INVALID_SOCKET) {
        std::cerr << "Unable to connect to server!" << std::endl;
        WSACleanup();
        return "";
    }

    // Create HTTP GET request
    std::string request = "GET " + path + " HTTP/1.1\r\n";
    request += "Host: " + host + "\r\n";
    request += "User-Agent: Custom-HTTP-Client/1.0\r\n";
    request += "Connection: close\r\n";
    request += "\r\n";

    std::cout << "Sending request to " << host << path << ":\n" << request << std::endl;

    // Send request
    result = send(connectSocket, request.c_str(), request.size(), 0);
    if (result == SOCKET_ERROR) {
        std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
        closesocket(connectSocket);
        WSACleanup();
        return "";
    }

    // Receive response
    char buffer[BUFFER_SIZE];
    std::string fullResponse;
    
    do {
        result = recv(connectSocket, buffer, BUFFER_SIZE - 1, 0);
        if (result > 0) {
            buffer[result] = '\0';
            fullResponse += buffer;
        } else if (result == 0) {
            std::cout << "Connection closed" << std::endl;
        } else {
            std::cerr << "Recv failed: " << WSAGetLastError() << std::endl;
        }
    } while (result > 0);

    // Cleanup
    closesocket(connectSocket);
    WSACleanup();

    return fullResponse;
}

// Parse and display HTTP response
void parseHttpResponse(const std::string& response) {
    size_t headerEnd = response.find("\r\n\r\n");
    
    if (headerEnd != std::string::npos) {
        std::string headers = response.substr(0, headerEnd);
        std::string body = response.substr(headerEnd + 4);

        std::cout << "\n=== HTTP Response Headers ===\n" << headers << std::endl;
        std::cout << "\n=== Response Body (first 500 chars) ===\n" << body.substr(0, 500) << std::endl;
    } else {
        std::cout << "\n=== Full Response ===\n" << response << std::endl;
    }
}

int main() {
    std::cout << "=== HTTP Client Demo ===" << std::endl;
    std::cout << "1. Connect to json.org" << std::endl;
    std::cout << "2. Connect to library.ru" << std::endl;
    std::cout << "3. Connect to example.com" << std::endl;
    std::cout << "Select server (1-3): ";
    
    int choice;
    std::cin >> choice;

    std::string host, path;
    
    switch (choice) {
        case 1:
            host = "www.json.org";
            path = "/";
            break;
        case 2:
            host = "www.library.ru";
            path = "/";
            break;
        case 3:
            host = "example.com";
            path = "/";
            break;
        default:
            host = "www.json.org";
            path = "/";
    }

    std::cout << "\nConnecting to " << host << path << "..." << std::endl;
    
    std::string response = sendHttpGetRequest(host, path);
    
    if (!response.empty()) {
        parseHttpResponse(response);
        
        // Save response to file
        std::ofstream outFile("http_response.txt");
        if (outFile.is_open()) {
            outFile << response;
            outFile.close();
            std::cout << "\nResponse saved to http_response.txt" << std::endl;
        }
    } else {
        std::cerr << "Failed to get response" << std::endl;
    }

    return 0;
}