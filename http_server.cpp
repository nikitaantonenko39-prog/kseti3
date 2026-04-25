// HTTP Server using TCP sockets
// filepath: http_server.cpp

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <fstream>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 4096

// Function to generate HTTP response
std::string createHttpResponse(const std::string& content, const std::string& statusCode = "200 OK") {
    std::string response = "HTTP/1.1 " + statusCode + "\r\n";
    response += "Content-Type: text/html; charset=utf-8\r\n";
    response += "Content-Length: " + std::to_string(content.size()) + "\r\n";
    response += "Connection: close\r\n";
    response += "\r\n";
    response += content;
    return response;
}

// Simple HTML page
std::string getHomePage() {
    return "<html><head><title>HTTP Server</title></head><body>"
           "<h1>Добро пожаловать на HTTP-сервер!</h1>"
           "<p>Этот сервер работает на C++ с использованием TCP-сокетов.</p>"
           "<p>Текущее время: " + std::string(__TIME__) + "</p>"
           "</body></html>";
}

int main() {
    // Initialize Winsock
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "WSAStartup failed: " << result << std::endl;
        return 1;
    }

    // Create socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    // Bind socket
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    result = bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    if (result == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Listen
    result = listen(serverSocket, SOMAXCONN);
    if (result == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "HTTP Server started on port " << PORT << std::endl;
    std::cout << "Open browser and navigate to http://localhost:" << PORT << std::endl;

    while (true) {
        // Accept connection
        SOCKET clientSocket = accept(serverSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
            continue;
        }

        std::cout << "Client connected!" << std::endl;

        // Receive HTTP request
        char buffer[BUFFER_SIZE] = {0};
        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            std::cout << "Received request:\n" << buffer << std::endl;

            // Parse HTTP request
            std::string request(buffer);
            std::string response;

            if (request.find("GET / ") != std::string::npos || 
                request.find("GET / HTTP") != std::string::npos) {
                response = createHttpResponse(getHomePage());
            } else if (request.find("GET /info") != std::string::npos) {
                std::string info = "<html><body><h1>Server Info</h1><p>Port: " + 
                                  std::to_string(PORT) + "</p></body></html>";
                response = createHttpResponse(info);
            } else {
                std::string notFound = "<html><body><h1>404 Not Found</h1></body></html>";
                response = createHttpResponse(notFound, "404 Not Found");
            }

            // Send HTTP response
            send(clientSocket, response.c_str(), response.size(), 0);
        }

        // Close client socket
        closesocket(clientSocket);
        std::cout << "Client disconnected" << std::endl;
    }

    // Cleanup
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}