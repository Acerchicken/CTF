// cd "c:\Users\admin\OneDrive\Desktop\CTF\" 
// gcc client.c -o client -lws2_32
// client.exe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>   // Thư viện socket cho Windows
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")  // Link thư viện Winsock

#define SERVER_IP "0.0.0.0"
#define SERVER_PORT 5000
#define BUFSIZE 1024

// Hàm khởi tạo socket và kết nối server
SOCKET init_socket() {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in server;

    // Khởi động Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed: %d\n", WSAGetLastError());
        exit(1);
    }

    // Tạo socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        exit(1);
    }

    // Cấu hình địa chỉ server
    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server.sin_addr);

    // Kết nối server
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        printf("Connect failed: %d\n", WSAGetLastError());
        closesocket(sock);
        WSACleanup();
        exit(1);
    }

    printf("Connected to server %s:%d\n", SERVER_IP, SERVER_PORT);
    return sock;
}

// Hàm nhận task từ server
int recv_task(SOCKET sock, char *buffer, int size) {
    int bytes = recv(sock, buffer, size - 1, 0);
    if (bytes <= 0) {
        return -1;
    }
    buffer[bytes] = '\0';
    printf("Received: %s\n", buffer);
    return 0;
}

// Hàm xử lý toán học
double solve_task(const char *task) {
    int a, b;
    char op;

    if (sscanf(task, "TASK:%d%c%d", &a, &op, &b) != 3) {
        printf("Parse error!\n");
        return 0;
    }

    double result = 0;
    switch (op) {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/': 
            if (b != 0) result = (double)a / b;
            else printf("Divide by zero!\n");
            break;
        default: 
            printf("Unknown operator!\n");
            break;
    }
    return result;
}

// Gửi kết quả về server
void send_answer(SOCKET sock, double result) {
    char buffer[BUFSIZE];
    snprintf(buffer, sizeof(buffer), "ANS:%f\n", result);
    send(sock, buffer, strlen(buffer), 0);
    printf("Sent answer: %s", buffer);
}

// Hàm đóng socket
void cleanup_socket(SOCKET sock) {
    closesocket(sock);
    WSACleanup();
}

// Main
int main() {
    SOCKET sock = init_socket();
    char buffer[BUFSIZE];

    while (1) {
        if (recv_task(sock, buffer, sizeof(buffer)) < 0) {
            printf("Connection closed.\n");
            break;
        }

        if (strncmp(buffer, "TASK:", 5) == 0) {
            double result = solve_task(buffer);
            send_answer(sock, result);
        }
    }

    cleanup_socket(sock);
    return 0;
}
