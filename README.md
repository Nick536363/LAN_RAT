# LAN RAT — a tool for remote access to devices in local network


## What is this project about?

This is simple **Remote Access Tool** (RAT), that allows to prepare **Remote Code Execution** (RCE) on some devices in **Local Area Network** (LAN). 


## How does it work?

This tool is based on the **reverse shell** method. This means that the machine running the client-side component of the program does not require an open port to receive data from the server-side component. The server waits for connections from clients, and when a client sends a request, the server can respond by delivering a payload. In this way, it is possible to **bypass the firewall**.

The program also encrypts all messages transmitted between the server and the client by performing an **XOR** (exclusive OR) operation on the message and a **mask**.


## What is this project made for?

The goal of this project is to **gain experience** working with *network sockets*, *fundamental cryptographic methods*, and an architecture that supports *multiple clients*.

**This project is not intended for use as malicious software**. The author created it **solely out of an interest in the concept** of building a custom RAT using the C programming language.

## How to use it?

You need to compile both `.c` files usuing C compiler:
- `server.c`: Compiles only on UNIX-like operating systems, as it is written in accordance with the POSIX standard.
- `client.c`: Compiles only on UNIX-like operating systems, as it is written in accordance with the POSIX standard.
- `client_win.c`: Compiles only on Windows systems, as it is written in accordance with Winsock2 and Ws2Tcpip libraries.

You can compile all files with the `.c` extension using the `make` utility, since all dependencies are specified in the `makefile`.

`TIP: to compile client_win.c you'll need MinGW gcc compiler.`


## Additional tools

In the files `client.c` and `client_win.c`, you can find the following code snippet:

```c
    strncpy(ip, IP_CRYPT, sizeof(IP_CRYPT));
    func(ip, MASK, strlen(ip));
```

The definition of the function `func()` and the macro definitions `MASK` and `IP_CRYPT` are located in the file `function.c`. An example of the `function.c` file is provided below:

```c
#define CMD_SIZE 1024
#define PORT 8080
#define MASK "qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]"
#define IP_CRYPT "@GKCDI[_ABkd"


void func(char *string, char *mask, int len){
    for(int symbol = 0; symbol < len; symbol++){
        string[symbol] = string[symbol] ^ mask[symbol];
    }
}

```


As you can see, `MASK` and `IP_CRYPT` contain rather peculiar data. In essence, they are intended to conceal the original IPv4 address.

Instead of the server's actual IPv4 address, an encrypted version of it is stored in `IP_CRYPT`.

But how does one obtain this encrypted version? That is precisely what `ip_crypter.c` is for.

This tool allows you to encrypt an original IPv4 address or, conversely, decrypt an already encrypted IPv4 address:

```bash
$ ./crypter.out
    Enter IP to crypt: 10.100.6.209
    Enter mask: qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]
    
    @GKCDI[_ABkd
$ 
```

As you can see, we have obtained the exact same string as before!

You can also try to decode this string back into the original IPv4 address, using the same mask:

```bash
$ ./crypter.out
    Enter IP to crypt: @GKCDI[_ABkd
    Enter mask: qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]\qwertyuiop[]
    
    10.100.6.209
$
```


And that’s it — `ip_crypter.c` simply helps you obtain an encrypted version of an IPv4 address, which can then be inserted into the `IP_CRYPT` macro definition.