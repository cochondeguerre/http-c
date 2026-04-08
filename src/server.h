#ifndef SERVER_H
#define SERVER_H

#include <stdint.h>
#include <winsock2.h>

struct http_server
{
    char *root;
    uint16_t port;
    WSADATA wsa_data;
    SOCKET server_socket;
    SOCKADDR_IN server;
};

struct http_request
{
    char method[8];
    char path[MAX_PATH];
    char version[16];
    char host[256];
    char connection[32];
};

int server_init(struct http_server *http_server);
int server_run(struct http_server *http_server);
void server_close(struct http_server *http_server);
void http_request_parse(struct http_request *req, const char *raw);
void serve_file(SOCKET sock, struct http_request request, const char *root);

#endif /* SERVER_H */
