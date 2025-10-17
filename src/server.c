/*
 * Server cho game "Đoán số"
 * Hỗ trợ nhiều client kết nối đồng thời qua TCP socket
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

#define PORT 8888
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

// Biến toàn cục cho game
int secret_number;           // Số bí mật cần đoán
int game_over = 0;           // Cờ đánh dấu game kết thúc
pthread_mutex_t lock;        // Mutex để đồng bộ hóa
int client_sockets[MAX_CLIENTS];  // Mảng lưu socket của các client
int client_count = 0;        // Số lượng client hiện tại

// Hàm broadcast message đến tất cả client
void broadcast_message(const char *message) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < client_count; i++) {
        send(client_sockets[i], message, strlen(message), 0);
    }
    pthread_mutex_unlock(&lock);
}

// Hàm xử lý mỗi client (chạy trong thread riêng)
void *client_handler(void *arg) {
    int client_sock = *(int *)arg;
    free(arg);  // Free ngay sau khi copy giá trị
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    int client_id;
    
    // Lưu socket vào mảng để broadcast
    pthread_mutex_lock(&lock);
    client_sockets[client_count] = client_sock;
    client_id = client_count;
    client_count++;
    pthread_mutex_unlock(&lock);
    
    printf("Client #%d connected\n", client_id);
    
    // Gửi welcome message
    sprintf(response, "Welcome! Guess a number between 1-100\n");
    send(client_sock, response, strlen(response), 0);
    
    // Vòng lặp nhận dự đoán từ client
    while (!game_over) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sock, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received <= 0) {
            printf("Client #%d disconnected\n", client_id);
            break;
        }
        
        int guess = atoi(buffer);
        printf("Client #%d guessed: %d\n", client_id, guess);
        
        // Kiểm tra dự đoán
        pthread_mutex_lock(&lock);
        
        if (game_over) {
            // Game đã kết thúc bởi client khác
            sprintf(response, "Game over! Someone else won. The number was %d\n", secret_number);
            send(client_sock, response, strlen(response), 0);
            pthread_mutex_unlock(&lock);
            break;
        }
        
        if (guess == secret_number) {
            // Client này thắng!
            game_over = 1;
            sprintf(response, "🎉 Congratulations! You win! The number was %d\n", secret_number);
            send(client_sock, response, strlen(response), 0);
            
            // Thông báo đến các client khác rằng họ thua
            sprintf(response, "😢 You lost! Client #%d won! The number was %d. Game over!\n", client_id, secret_number);
            for (int i = 0; i < client_count; i++) {
                if (client_sockets[i] != client_sock) {  // Không gửi cho người thắng
                    send(client_sockets[i], response, strlen(response), 0);
                }
            }
            
            pthread_mutex_unlock(&lock);
            printf("\n=====================================\n");
            printf("🎉 GAME OVER! Client #%d won the game!\n", client_id);
            printf("Secret number was: %d\n", secret_number);
            printf("All other clients will be disconnected.\n");
            printf("=====================================\n\n");
            
            // Đợi một chút để message được gửi đi
            usleep(100000);  // 100ms
            
            // Disconnect tất cả client thua
            pthread_mutex_lock(&lock);
            for (int i = 0; i < client_count; i++) {
                if (client_sockets[i] != client_sock) {
                    close(client_sockets[i]);
                }
            }
            pthread_mutex_unlock(&lock);
            
            // Đếm ngược trước khi đóng server
            printf("Server will shut down in:\n");
            for (int countdown = 10; countdown > 0; countdown--) {
                printf("%d...\n", countdown);
                sleep(1);
            }
            printf("0! Shutting down server now.\n\n");
            
            break;
        } else if (guess < secret_number) {
            sprintf(response, "Too low! Try again.\n");
        } else {
            sprintf(response, "Too high! Try again.\n");
        }
        
        pthread_mutex_unlock(&lock);
        send(client_sock, response, strlen(response), 0);
    }
    
    // Đóng kết nối
    close(client_sock);
    
    // Xóa socket khỏi mảng
    pthread_mutex_lock(&lock);
    for (int i = client_id; i < client_count - 1; i++) {
        client_sockets[i] = client_sockets[i + 1];
    }
    client_count--;
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

// Hàm main - Khởi tạo server
int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    printf("Starting server...\n");
    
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
    
    // Set socket option để reuse address (tránh lỗi "Address already in use")
    int opt = 1;
    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        return 1;
    }
    
    // Cấu hình địa chỉ server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;  // Lắng nghe trên tất cả interface
    server_addr.sin_port = htons(PORT);
    
    // Bind socket với địa chỉ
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
    printf("Waiting for incoming connections...\n");
    
    // Vòng lặp chấp nhận client
    while (!game_over) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
        
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }
        
        // Tạo thread mới cho client
        pthread_t thread;
        int *client_sock_ptr = malloc(sizeof(int));
        *client_sock_ptr = client_sock;
        
        if (pthread_create(&thread, NULL, client_handler, client_sock_ptr) != 0) {
            printf("Could not create thread\n");
            close(client_sock);
            free(client_sock_ptr);
        } else {
            pthread_detach(thread);  // Detach thread để tự động cleanup
        }
    }
    
    printf("\nGame finished! Cleaning up...\n");
    
    // Cleanup
    close(server_sock);
    pthread_mutex_destroy(&lock);
    
    return 0;
}

