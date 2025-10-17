/*
 * Server đơn luồng cho game "Đoán số"
 * Các client chơi tuần tự, lần lượt từng người một
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <fcntl.h>

#define PORT 8888
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

// Cấu trúc lưu thông tin client
typedef struct {
    int socket;
    int id;
    int active;
    char name[50];
} Client;

// Biến toàn cục cho việc kiểm tra kết nối mới
int game_started = 0;
int server_sock_global = -1;
pthread_mutex_t lock;

// Thread để từ chối kết nối mới khi đang có người chơi
void *reject_new_connections(void *arg) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    char response[BUFFER_SIZE];
    
    while (1) {
        // Kiểm tra kết nối mới
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(server_sock_global, &read_fds);
        
        struct timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;
        
        int activity = select(server_sock_global + 1, &read_fds, NULL, NULL, &timeout);
        
        if (activity > 0 && FD_ISSET(server_sock_global, &read_fds)) {
            int new_socket = accept(server_sock_global, (struct sockaddr *)&client_addr, &client_addr_len);
            
            if (new_socket >= 0) {
                pthread_mutex_lock(&lock);
                if (game_started) {
                    printf("⚠️  Rejected new connection (another player is playing)\n");
                    sprintf(response, "❌ Sorry! Another player is currently playing. Please try again later.\n");
                    send(new_socket, response, strlen(response), 0);
                    usleep(100000);  // Đợi message được gửi
                    close(new_socket);
                }
                pthread_mutex_unlock(&lock);
            }
        }
    }
    
    return NULL;
}

int main() {
    int server_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    Client clients[MAX_CLIENTS];
    int client_count = 0;
    int secret_number;
    int game_over = 0;
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    
    printf("Starting single-threaded server...\n");
    
    // Khởi tạo mutex
    pthread_mutex_init(&lock, NULL);
    
    // Random số bí mật
    srand(time(NULL));
    secret_number = rand() % 100 + 1;
    printf("Secret number generated: %d (shhh!)\n", secret_number);
    
    // Tạo socket
    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Could not create socket");
        return 1;
    }
    printf("Socket created.\n");
    
    // Set socket option để reuse address
    int opt = 1;
    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        return 1;
    }
    
    // Cấu hình địa chỉ server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind socket
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_sock);
        return 1;
    }
    printf("Bind done on port %d.\n", PORT);
    
    // Lắng nghe kết nối
    if (listen(server_sock, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_sock);
        return 1;
    }
    
    // Lưu server socket để thread khác dùng
    server_sock_global = server_sock;
    
    // Tạo thread để từ chối kết nối mới khi game đang chơi
    pthread_t reject_thread;
    pthread_create(&reject_thread, NULL, reject_new_connections, NULL);
    pthread_detach(reject_thread);
    
    printf("Waiting for a player to join...\n\n");
    
    // Chờ 1 người chơi duy nhất
    int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
    
    if (client_sock < 0) {
        perror("Accept failed");
        close(server_sock);
        return 1;
    }
    
    clients[0].socket = client_sock;
    clients[0].id = 0;
    clients[0].active = 1;
    sprintf(clients[0].name, "Player1");
    client_count = 1;
    
    printf("✓ Player connected!\n");
    printf("\n=====================================\n");
    printf("Game started with 1 player!\n");
    printf("=====================================\n\n");
    
    // Đánh dấu game đã bắt đầu (để từ chối kết nối mới)
    pthread_mutex_lock(&lock);
    game_started = 1;
    pthread_mutex_unlock(&lock);
    
    // Gửi welcome message
    sprintf(response, "🎮 Welcome! Guess a number between 1-100.\n");
    send(client_sock, response, strlen(response), 0);
    
    // Vòng lặp chính - xử lý 1 người chơi duy nhất
    int guess_count = 0;
    
    while (!game_over) {
        // Nhận dự đoán từ client
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sock, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received <= 0) {
            printf("Player disconnected\n");
            break;
        }
        
        int guess = atoi(buffer);
        guess_count++;
        printf("Player guessed: %d (Attempt #%d)\n", guess, guess_count);
        
        // Kiểm tra dự đoán
        if (guess == secret_number) {
            // Client thắng!
            game_over = 1;
            
            printf("\n=====================================\n");
            printf("🎉 GAME OVER! Player won!\n");
            printf("Secret number was: %d\n", secret_number);
            printf("Total attempts: %d\n", guess_count);
            printf("=====================================\n\n");
            
            sprintf(response, "\n🎉 Congratulations! You win! The number was %d\nTotal attempts: %d\n", secret_number, guess_count);
            send(client_sock, response, strlen(response), 0);
            
            break;
            
        } else if (guess < secret_number) {
            sprintf(response, "Too low! ⬆️ Try again.\n");
            send(client_sock, response, strlen(response), 0);
            
        } else {
            sprintf(response, "Too high! ⬇️ Try again.\n");
            send(client_sock, response, strlen(response), 0);
        }
    }
    
    // Đợi một chút để message được gửi đi
    usleep(100000);
    
    // Đếm ngược trước khi đóng server
    printf("\nServer will shut down in:\n");
    for (int countdown = 10; countdown > 0; countdown--) {
        printf("%d...\n", countdown);
        sleep(1);
    }
    printf("0! Shutting down server now.\n\n");
    
    // Cleanup - đóng tất cả kết nối
    for (int i = 0; i < client_count; i++) {
        if (clients[i].active) {
            close(clients[i].socket);
        }
    }
    close(server_sock);
    pthread_mutex_destroy(&lock);
    
    printf("Game finished! Server closed.\n");
    
    return 0;
}
