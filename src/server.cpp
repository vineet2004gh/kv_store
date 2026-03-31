#include "server.h"
#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstring>

#include "parser.h"
#include "kv_store.h"

using namespace std;

KVStore kv;

Server::Server(int port) : port(port), pool(4) {}

void Server::start(){
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(server_fd == 0){
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if(bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0){
        perror("bind failure");
        exit(EXIT_FAILURE);
    }

    listen(server_fd,10);
    cout << "Server listening on port " << port << '\n';

    while(true){
        int addrlen = sizeof(address);
        int client_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);

        if(client_socket < 0){
            perror("accept");
            continue;
        }

        pool.enqueue([this,client_socket](){
            handle_client(client_socket);
        });
    }
}

void Server::handle_client(int client_socket){
    char buffer[1024] = {0};

    while(true){
        int bytes = read(client_socket, buffer, sizeof(buffer));
        if (bytes <= 0) break;

        string input(buffer, bytes);
        cout << "Received: " << input << "\n";
        auto tokens = split(input);
        string response = kv.execute(tokens);
        send(client_socket,response.c_str(),response.size(),0);
    }

    close(client_socket);
}