// http_server_simple.cpp - HTTP сервер
#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

int main() {
    // Создаем сокет сервера
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    
    bind(server_sock, (sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_sock, 5);
    
    cout << "HTTP сервер запущен на порту 8080" << endl;
    cout << "Откройте в браузере: http://localhost:8080" << endl;
    
    while (true) {
        // Принимаем клиента
        sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(server_sock, (sockaddr*)&client_addr, &client_len);
        
        // Получаем запрос
        char buffer[1024];
        recv(client_sock, buffer, sizeof(buffer), 0);
        cout << "Получен запрос:" << endl << buffer << endl;
        
        // Отправляем ответ
        string response = 
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n\r\n"
            "<!DOCTYPE html>"
            "<html><head><title>C++ HTTP Server</title></head>"
            "<body><h1>Привет от C++ HTTP сервера!</h1>"
            "<p>Этот ответ сгенерирован программой на C++</p>"
            "<p>Ваш запрос был успешно обработан</p></body></html>";
        
        send(client_sock, response.c_str(), response.length(), 0);
        close(client_sock);
    }
    
    close(server_sock);
    return 0;
}