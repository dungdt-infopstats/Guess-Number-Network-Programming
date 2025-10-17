# 🎮 Game Đoán Số (Guess Number Game)

## 👥 Nhóm tác giả
- **Đỗ Trí Dũng** - MSSV: 22025501
- **Nguyễn Minh Châu** - MSSV: 22025517
- **Nguyễn Gia Bảo** - MSSV: 22025514
- **Vũ Tuấn Hùng** - MSSV: 22025515

---

## 📖 Giới thiệu

Game Đoán Số là một ứng dụng mạng client-server được viết bằng C, sử dụng TCP socket để kết nối nhiều người chơi. Game có hai chế độ:
- **Server đa luồng (Multi-threaded)**: Nhiều người chơi đồng thời, ai đoán đúng trước thì thắng
- **Server đơn luồng (Single-player)**: Chỉ 1 người chơi duy nhất, những người khác phải chờ

---

## 🎯 Luật chơi

- Server tạo một số ngẫu nhiên từ **1 đến 100**
- Người chơi nhập số dự đoán
- Server phản hồi:
  - ✅ **"Congratulations! You win!"** - Đoán đúng
  - ⬆️ **"Too low!"** - Số đoán nhỏ hơn số bí mật
  - ⬇️ **"Too high!"** - Số đoán lớn hơn số bí mật

### Chế độ đa luồng:
- Nhiều người chơi cùng lúc
- Ai đoán đúng trước thì thắng
- Người thắng nhận thông báo chiến thắng
- Những người còn lại nhận thông báo thua và bị disconnect
- Server đếm ngược 10 giây rồi tự động tắt

### Chế độ đơn người chơi:
- Chỉ 1 người chơi được phép kết nối
- Người khác kết nối sẽ bị từ chối với thông báo
- Người chơi đoán cho đến khi thắng
- Hiển thị số lần đoán khi thắng
- Server đếm ngược 10 giây rồi tự động tắt

---

## 🛠️ Yêu cầu hệ thống

### Trên Linux:
- Hệ điều hành Linux (Ubuntu, Debian, Fedora, etc.)
- GCC compiler
- Make utility
- Thư viện pthread (thường có sẵn)

### Trên Windows:
Cần cài đặt **WSL (Windows Subsystem for Linux)**:

1. Mở **PowerShell** với quyền Administrator
2. Chạy lệnh:
   ```powershell
   wsl --install
   ```
3. Khởi động lại máy tính
4. Sau khi khởi động lại, WSL sẽ tự động cài đặt Ubuntu
5. Tạo username và password cho Ubuntu
6. Cài đặt các công cụ cần thiết:
   ```bash
   sudo apt update
   sudo apt install gcc make -y
   ```

---

## 📁 Cấu trúc thư mục

```
Guess Number/
├── src/
│   ├── server.c          # Server đa luồng (multi-threaded)
│   ├── server_single.c   # Server đơn người chơi (single-player)
│   └── client.c          # Client
├── Makefile              # File build tự động
└── README.md             # File hướng dẫn này
```

---

## 🚀 Hướng dẫn cài đặt và chạy

### 1. Clone hoặc tải project về

```bash
# Di chuyển vào thư mục project
cd "Guess Number"
```

### 2. Compile tất cả

```bash
make
```

Hoặc compile từng phần:
```bash
make server          # Compile server đa luồng
make server_single   # Compile server đơn người chơi
make client          # Compile client
```

---

## 🎮 Cách chơi

### 🟢 Chế độ 1: Server đa luồng (Nhiều người chơi đồng thời)

#### **Bước 1: Chạy server**
```bash
make run-server
```
Hoặc:
```bash
./server
```

Server sẽ hiển thị:
```
Starting server...
Socket created.
Bind done on port 8888.
Secret number generated: XX (shhh!)
Waiting for incoming connections...
```

#### **Bước 2: Chạy client (trên nhiều terminal/máy khác nhau)**

**Terminal 1 (Client 1):**
```bash
make run-client
```

**Terminal 2 (Client 2):**
```bash
make run-client
```

**Terminal 3 (Client 3):**
```bash
make run-client
```

#### **Bước 3: Chơi game**
- Mỗi client nhập số từ 1-100
- Ai đoán đúng trước thì thắng
- Người thắng nhận thông báo: `🎉 Congratulations! You win!`
- Người thua nhận thông báo: `😢 You lost! Client #X won! Game over!`
- Server tự động đóng sau 10 giây

---

### 🔵 Chế độ 2: Server đơn người chơi (1 người duy nhất)

#### **Bước 1: Chạy server**
```bash
make run-single
```
Hoặc:
```bash
./server_single
```

Server sẽ hiển thị:
```
Starting single-threaded server...
Socket created.
Bind done on port 8888.
Secret number generated: XX (shhh!)
Waiting for a player to join...
```

#### **Bước 2: Chạy client (chỉ 1 người được phép)**

**Terminal khác (Client):**
```bash
make run-client
```

#### **Bước 3: Người khác cố kết nối**

Nếu có người thứ 2 cố kết nối:
```bash
make run-client
```

Họ sẽ nhận thông báo:
```
❌ Sorry! Another player is currently playing. Please try again later.
```
Và bị disconnect ngay lập tức.

#### **Bước 4: Chơi game**
- Người chơi duy nhất nhập số từ 1-100
- Chơi cho đến khi đoán đúng
- Khi thắng, hiển thị tổng số lần đoán
- Server tự động đóng sau 10 giây

---

## 🌐 Kết nối từ máy khác (Không phải localhost)

### Trên Linux thuần:

1. **Tìm địa chỉ IP của máy chạy server:**
   ```bash
   ip addr show
   # hoặc
   hostname -I
   ```
   Ví dụ IP: `192.168.1.100`

2. **Đảm bảo firewall cho phép kết nối cổng 8888:**
   ```bash
   sudo ufw allow 8888/tcp
   ```

3. **Trên máy client, sửa file `src/client.c`:**
   ```c
   #define SERVER_IP "192.168.1.100"  // Thay bằng IP của máy server
   ```

4. **Compile lại client:**
   ```bash
   make client
   ```

5. **Chạy client:**
   ```bash
   make run-client
   ```

---

### Trên Windows với WSL:

WSL chạy trong một mạng ảo riêng, nên cần **forward port** từ WSL ra Windows.

#### **Phương pháp 1: Port Forwarding thủ công (Khuyến nghị)**

1. **Chạy server trong WSL:**
   ```bash
   make run-server
   # hoặc
   make run-single
   ```

2. **Tìm địa chỉ IP của WSL:**
   ```bash
   ip addr show eth0 | grep inet
   ```
   Ví dụ: `172.18.192.1`

3. **Mở PowerShell trên Windows với quyền Administrator và chạy:**
   ```powershell
   # Forward port 8888 từ Windows sang WSL
   netsh interface portproxy add v4tov4 listenport=8888 listenaddress=0.0.0.0 connectport=8888 connectaddress=172.18.192.1
   ```
   ⚠️ **Thay `172.18.192.1` bằng IP WSL của bạn**

4. **Cho phép port 8888 qua Windows Firewall:**
   ```powershell
   New-NetFirewallRule -DisplayName "Game Guess Number" -Direction Inbound -LocalPort 8888 -Protocol TCP -Action Allow
   ```

5. **Tìm địa chỉ IP của máy Windows:**
   ```powershell
   ipconfig
   ```
   Tìm dòng **IPv4 Address** của card mạng đang dùng (WiFi/Ethernet)
   Ví dụ: `192.168.1.50`

6. **Trên máy client (máy khác), sửa file `src/client.c`:**
   ```c
   #define SERVER_IP "192.168.1.50"  // IP của máy Windows (không phải WSL)
   ```

7. **Compile và chạy client:**
   ```bash
   make client
   make run-client
   ```

#### **Kiểm tra port forwarding:**
```powershell
# Xem danh sách port đang forward
netsh interface portproxy show all
```

#### **Xóa port forwarding (khi không cần nữa):**
```powershell
netsh interface portproxy delete v4tov4 listenport=8888 listenaddress=0.0.0.0
```

---

#### **Phương pháp 2: Sử dụng mirrored mode (WSL 2.0+)**

Nếu dùng WSL phiên bản mới (Windows 11 22H2 trở lên):

1. Tạo file `.wslconfig` trong `C:\Users\<YourUsername>\`:
   ```ini
   [wsl2]
   networkingMode=mirrored
   ```

2. Khởi động lại WSL:
   ```powershell
   wsl --shutdown
   wsl
   ```

3. Server sẽ tự động lắng nghe trên cả IP Windows và WSL

---

## 🧹 Dọn dẹp

Xóa tất cả file đã compile:
```bash
make clean
```

---

## 📝 Sửa đổi cấu hình

### Thay đổi địa chỉ IP server (client.c)

Mở file `src/client.c` và sửa dòng:
```c
#define SERVER_IP "10.11.74.209"  // Thay đổi IP tại đây
```

Ví dụ:
- Localhost: `"127.0.0.1"`
- LAN: `"192.168.1.100"`
- Internet: `"203.123.45.67"`

### Thay đổi cổng (port)

Mở file `src/server.c` hoặc `src/server_single.c` và `src/client.c`, sửa:
```c
#define PORT 8888  // Thay đổi port tại đây
```

**Lưu ý:** Phải sửa cả server và client để cùng port!

---

## ⚠️ Xử lý lỗi thường gặp

### 1. `Bind failed: Address already in use`
**Nguyên nhân:** Port 8888 đang được sử dụng bởi tiến trình khác

**Giải pháp:**
```bash
# Tìm tiến trình đang dùng port 8888
sudo netstat -tulpn | grep 8888

# Hoặc
sudo lsof -i :8888

# Kill tiến trình (thay PID bằng số thực tế)
kill -9 <PID>
```

### 2. `Connection refused`
**Nguyên nhân:** Server chưa chạy hoặc IP/port sai

**Giải pháp:**
- Đảm bảo server đã chạy
- Kiểm tra lại IP và port trong `client.c`
- Kiểm tra firewall

### 3. Client không kết nối được từ máy khác
**Giải pháp:**
- Kiểm tra firewall trên máy server
- Kiểm tra IP có đúng không
- Nếu dùng WSL, đảm bảo đã forward port

### 4. `pthread.h: No such file or directory`
**Nguyên nhân:** Đang compile trên Windows không có WSL

**Giải pháp:** Phải compile trong WSL hoặc Linux

---

## 🎯 Tính năng nổi bật

### Server đa luồng:
- ✅ Hỗ trợ nhiều client đồng thời (tối đa 10)
- ✅ Xử lý song song bằng pthread
- ✅ Người thắng được thông báo ngay
- ✅ Những người khác tự động disconnect
- ✅ Đếm ngược 10 giây trước khi đóng server

### Server đơn người chơi:
- ✅ Chỉ cho phép 1 người chơi
- ✅ Từ chối kết nối mới với thông báo rõ ràng
- ✅ Thread riêng để xử lý kết nối không mong muốn
- ✅ Đếm số lần đoán
- ✅ Đếm ngược 10 giây trước khi đóng server

### Client:
- ✅ Giao diện terminal thân thiện
- ✅ Kiểm tra input hợp lệ (1-100)
- ✅ Nhận thông báo real-time từ server
- ✅ Tự động thoát khi game kết thúc

---

## 📚 Kiến thức áp dụng

- **Socket Programming**: TCP/IP, client-server architecture
- **Multi-threading**: pthread, mutex, thread synchronization
- **Network Programming**: bind, listen, accept, send, recv
- **C Programming**: struct, pointer, memory management
- **Linux System Programming**: select(), file descriptors
- **Build Tools**: Makefile, compilation process

---

## 📞 Hỗ trợ

Nếu gặp vấn đề, vui lòng liên hệ với các thành viên trong nhóm:
- Đỗ Trí Dũng - 22025501
- Nguyễn Minh Châu - 22025517
- Nguyễn Gia Bảo - 22025514
- Vũ Tuấn Hùng - 22025515

---

## 📄 License

Đây là project học tập, được phát triển cho mục đích giáo dục.

---

## 🎉 Chúc bạn chơi game vui vẻ!

```
  _____ _    _ ______  _____ _____   _   _ _    _ __  __ ____  ______ _____  
 / ____| |  | |  ____|/ ____/ ____| | \ | | |  | |  \/  |  _ \|  ____|  __ \ 
| |  __| |  | | |__  | (___| (___   |  \| | |  | | \  / | |_) | |__  | |__) |
| | |_ | |  | |  __|  \___ \\___ \  | . ` | |  | | |\/| |  _ <|  __| |  _  / 
| |__| | |__| | |____ ____) |___) | | |\  | |__| | |  | | |_) | |____| | \ \ 
 \_____|\____/|______|_____/_____/  |_| \_|\____/|_|  |_|____/|______|_|  \_\
                                                                               
```
