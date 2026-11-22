#include <string.h>

void xor_string(char *string, char *mask, size_t len){
    for(int symbol = 0; symbol < len; symbol++){
        string[symbol] = string[symbol] ^ mask[symbol];
    }
}