

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "server.h"

void lauch(struct Server *server) {
        char buffer[3000];
        printf("===== Esperando pela conexão =====\n");

        int address_length = sizeof(server->address);
        int new_socket = accept(server->socket, (struct sockaddr *)&server->address, (socklen_t *)&address_length);

        read(new_socket,buffer,3000);

        printf("%s\n", buffer);

        char *hello = "o header vai aqui";
        write(new_socket, hello, strlen(hello));
        close(new_socket);
}

int main () {
        struct Server server = server_constructor(
                AF_INET,
                SOCK_STREAM,
                0,
                INADDR_ANY,
                80,
                10
                lauch
        );
        server.launch(&server);
}
