#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "function.c"
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <pthread.h>


#define PORT 8080
#define MAX_CLIENTS 96
#define MASK "" 

int clients = 0;
int current_client = 0;
struct sockaddr_in addr_list[MAX_CLIENTS] = {}; 
int fd_list[MAX_CLIENTS] = {};

void *console_thread(void *arg)
{
    char cmd[512] = {};

    for(;;){
        memset(cmd, 0, sizeof(cmd));
        printf("$ ");

        while (fgets(cmd, 511, stdin) == NULL) continue;

        if(cmd[0] == 'l'){
            for(int client = 0; client < clients; client++){
                char ip[INET_ADDRSTRLEN] = {};
                inet_ntop(AF_INET, &addr_list[client].sin_addr, ip, INET_ADDRSTRLEN);
                printf("%d. %s\n",client, ip);
            }
            continue;
        }
        else if(cmd[0] == '@'){
            printf("select current client: ");
            while(scanf("%d", &current_client) < 1) continue;
            char ip[INET_ADDRSTRLEN] = {};
            inet_ntop(AF_INET, &addr_list[current_client].sin_addr, ip, INET_ADDRSTRLEN);
            printf("Switched to %s\n", ip);
            continue;
        }

        else if(cmd[0] == '!'){
            char to_kill[32] = {};
            printf("proccess to kill: ");
            while(scanf("%31s", to_kill) < 1) continue;
            sprintf(cmd, "TASKKILL /IM /F %s", to_kill);
            puts(cmd);
            continue;
        }
        
        
        func(cmd, MASK, strlen(cmd));
        send(fd_list[current_client], cmd, sizeof(cmd), 0);
    }

    return NULL;
}


int main()
{
    int server_fd, new_socket;
    ssize_t valread;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
    pthread_t console;


    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET,SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Привязка сокета к порту
    if (bind(server_fd, (struct sockaddr*)&address,sizeof(address))== -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    int flags = fcntl(server_fd, F_GETFL, 0);
    if(fcntl(server_fd, F_SETFL, flags | O_NONBLOCK) == -1){
        perror("fcntl()");
        exit(EXIT_FAILURE);
    }

    int stdin_flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    if (fcntl(STDIN_FILENO, F_SETFL, stdin_flags | O_NONBLOCK) == -1){
        perror("fcntl()");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&console, NULL, console_thread, NULL) != 0) {
        perror("pthread_create");
        return 1;
    }
    
    // Главный цикл

    for(;;){
        if ((new_socket = accept(server_fd, (struct sockaddr*)(addr_list+clients),&addrlen)) == -1) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                
            }
            else {
                perror("accept()");
            }
        }
        else {
            char ip[INET_ADDRSTRLEN] = {};
            inet_ntop(AF_INET, &addr_list[clients].sin_addr, ip, INET_ADDRSTRLEN);
            fd_list[clients] = new_socket;
            printf("\n[NEW] %s\n", ip);
            clients++;
        }
    }

    return 0;
}