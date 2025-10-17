/*
 * Client cho game "Đoán số"
 * Kết nối đến server và gửi các dự đoán
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_IP "10.11.74.209"  // Localhost
#define PORT 8888
#define BUFFER_SIZE 256

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];
    int guess;
    
    // Tạo socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Could not create socket");
        return 1;
    }
    printf("Socket created.\n");
    
    // Cấu hình địa chỉ server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    
    // Kết nối đến server
    printf("Connecting to server %s:%d...\n", SERVER_IP, PORT);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return 1;
    }
    printf("Connected to server!\n\n");
    
    // Nhận welcome message
    memset(buffer, 0, BUFFER_SIZE);
    recv(sock, buffer, BUFFER_SIZE - 1, 0);
    printf("Server: %s\n", buffer);
    
    // Vòng lặp chính: nhập số và gửi đến server
    while (1) {
        printf("Enter your guess (1-100): ");
        
        // Đọc input từ người dùng
        if (scanf("%d", &guess) != 1) {
            // Xóa buffer nếu input không hợp lệ
            while (getchar() != '\n');
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        
        // Kiểm tra phạm vi
        if (guess < 1 || guess > 100) {
            printf("Please enter a number between 1 and 100.\n");
            continue;
        }
        
        // Gửi dự đoán đến server
        sprintf(message, "%d", guess);
        if (send(sock, message, strlen(message), 0) < 0) {
            printf("Send failed\n");
            break;
        }
        
        // Nhận phản hồi từ server
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received <= 0) {
            printf("Server disconnected.\n");
            break;
        }
        
        printf("Server: %s\n", buffer);
        
        // Kiểm tra nếu game kết thúc
        if (strstr(buffer, "win") != NULL || strstr(buffer, "Game over") != NULL) {
            printf("\n=== GAME FINISHED ===\n");
            break;
        }
    }
    
    // Cleanup
    close(sock);
    
    printf("\nPress Enter to exit...");
    getchar();
    getchar();
    
    return 0;
}

