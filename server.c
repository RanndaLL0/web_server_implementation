

#include "server.h"
#include <stdio.h>
#include <stdlib.h>


struct Server server_constructor(int domain,int service, int protocol, u_long interface, int port, int backlog, void(*lauch)(struct Server *server)) {
        struct Server server;

        server.domain = domain;
        server.service = service;
        server.protocol = protocol;
        server.interface = interface;
        server.port = port;
        server.backlog = backlog;

        server.address.sin_family = domain;
        server.address.sin_addr_port = htons(port);
        server.address.sin_sddr.s_addr = htonl(interface);

        server.socket = socket(domain, service, protocol);

        if (server.socket == 0) {
                perror("Erro ao conectar o socket");
                exit(1);
        }

        if ((bind(server.socket, (struct sockaddr *)&server.address, sizeof(server.address))) < 0) {

                perror("Erro ao criar o bind do socket");
                exit(1);
        }

        if ((listen(server.socket, server.backlog)) < 0 ) {
                perror("Erro ao iniciar o server");
                exit(1);
        }

        server.lauch = lauch;

        return server;

}
