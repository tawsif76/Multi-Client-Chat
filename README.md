# Multi-Client Chat Application Using TCP Sockets

This project implements a simple multi-client chat system using TCP sockets in C++.  
The server uses the `select()` system call to handle multiple clients simultaneously and broadcast messages in real time.

---

## 📦 Installation

Make sure you have a C++ compiler installed:

```bash
sudo apt update
sudo apt install g++
```

---

## ⚙️ Compilation

### Compile the server:

```bash
g++ server.cpp -o server
```

### Compile the client:

```bash
g++ client.cpp -o client
```

---

## 🚀 Usage

### Start the server:

```bash
./server
```

### Start one or more clients:

```bash
./client
```

Each client can send messages, and the server broadcasts them to all connected users.

---

## ⚠️ Caveat

Sometimes, if you **kill the server and restart it immediately**, you may get an error like **"Server is already in use"**.  
This happens because the OS keeps the port in **TIME_WAIT** state for a short duration.  
**Just wait a few seconds and run the server again.**
