#pragma once
#include <string>
#include "threadpool.h"

class Server{
    public:
        Server(int port);
        void start();

    private:
        int port;
        int server_fd;
        ThreadPool pool;
        void handle_client(int client_socket);
};