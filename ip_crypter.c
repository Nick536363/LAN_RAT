#include "function.c" 
#include <stdio.h>
#include <string.h>


int main(void)
{
    char ip[16] = {};
    char mask[255] = {};
    printf("Enter IP to crypt: ");
    scanf("%15s", ip);
    printf("Enter mask: ");
    scanf("%254s", mask);
    xor_string(ip, mask, strlen(ip));
    puts(ip);
    return 0;
}