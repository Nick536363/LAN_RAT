CC = gcc
WIN_CC = x86_64-w64-mingw32-gcc

CFLAGS = -Wall -Wextra

all: server.out client.out client.exe crypter.out

server.out: server.c function.c
	$(CC) $(CFLAGS) server.c function.c -o server.out

client.out: client.c function.c
	$(CC) $(CFLAGS) client.c function.c -o client.out

client.exe: client_win.c function.c
	$(WIN_CC) $(CFLAGS) client_win.c function.c -o client.exe -lws2_32

crypter.out: ip_crypter.c
	$(CC) $(CFLAGS) ip_crypter.c -o crypter.out

clean:
	rm -f *.out *.exe

.PHONY: all clean