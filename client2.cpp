// http_client_simple.cpp - HTTP клиент
#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

using namespace std;

int main() {
    // Создаем сокет
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        cerr << "Ошибка сокета" << endl;
        return 1;
    }

    // Подключаемся к json.org
    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(80);
    
    hostent* host = gethostbyname("json.org");
    memcpy(&server.sin_addr, host->h_addr, host->h_length);
    
    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) {
        cerr << "Ошибка подключения" << endl;
        close(sock);
        return 1;
    }

    // Отправляем GET запрос
    string request = "GET / HTTP/1.1\r\n"
                     "Host: json.org\r\n"
                     "Connection: close\r\n\r\n";
    
    send(sock, request.c_str(), request.length(), 0);
    
    // Получаем ответ
    char buffer[4096];
    int bytes;
    cout << "Ответ от json.org:" << endl;
    cout << "==================" << endl;
    
    while ((bytes = recv(sock, buffer, sizeof(buffer)-1, 0)) > 0) {
        buffer[bytes] = '\0';
        cout << buffer;
    }
    
    close(sock);
    return 0;
}