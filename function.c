void xor_string(char *string, char *mask, int len){
    for(int symbol = 0; symbol < len; symbol++){
        string[symbol] = string[symbol] ^ mask[symbol];
    }
}