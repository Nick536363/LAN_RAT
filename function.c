#define CMD_SIZE 1024
#define PORT 8080
#define MASK "qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]"
#define IP_CRYPT "@GKCDI[_ABkd"


void func(char *string, char *mask, int len){
    for(int symbol = 0; symbol < len; symbol++){
        string[symbol] = string[symbol] ^ mask[symbol];
    }
}