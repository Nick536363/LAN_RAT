import socket
from cryptography.fernet import Fernet, InvalidToken
import threading
import select


def get_ip():
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

    try:
        s.connect(("8.8.8.8", 80))
        ip = s.getsockname()[0]
    finally:
        s.close()
    return ip


def handle_connection(conn, addr, sockets, clients):
    print(f"[NEW] {addr} appeared.")
    sockets.append(conn)
    clients.append([conn, addr])


def accept_clients(socket_list, clients, server_socket):
    while True:
        read_sockets, __, except_sockets = select.select(socket_list, [], socket_list)

        for ready in read_sockets:
            if ready == server_socket:
                conn, addr = server_socket.accept()
                handle_connection(conn, addr, socket_list, clients)
        for broken in except_sockets:
            print(f"[DISCONNECT] {broken}")


KEY = b''
PORT = 8888
SERVER = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
IP = get_ip()
socket_list = [SERVER]
clients = []
current_socket = 0
fernet = Fernet(KEY)


SERVER.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
SERVER.bind((IP ,PORT))

SERVER.listen()

threading.Thread(target=accept_clients, args=(socket_list, clients, SERVER), daemon=True).start()
while True:
    cmd = input("$ ").strip()
    if cmd == "": 
        continue
    elif cmd[0] == "@":
        current_socket = int(cmd[1:])
        print(f"switched to {current_socket}. {clients[current_socket][1]}")
        continue
    elif cmd == "LIST":
        for index, client in enumerate(clients):
            print(f"{index}. {client[1]}")
        continue
    elif cmd[0] == "#":
        to_delete = int(cmd[1:])
        del clients[to_delete]
        continue
    else if cmd[0] == "!":
        cmd = "TASKKILL /IM /F "+cmd[1:]
    
    clients[current_socket][0].sendall(fernet.encrypt(cmd.encode("utf-8")))