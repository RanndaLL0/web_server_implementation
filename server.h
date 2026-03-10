#ifndef Server_h

#define Server_h 

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>

struct Server {
        int domain;
        int service;
        int protocol;
        u_long interface;
        int port;
        int backlog;

        struct sockaddr_in address;

        int socket;

        void (*lauch)(struct Server *server);
};

struct Server server_constructor(int domain,int service, int protocol, u_long interface, int port, int backlog, void(*lauch)(struct Server *server));

#endif // !Server_h
