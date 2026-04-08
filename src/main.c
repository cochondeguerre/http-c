#include <stdio.h>

#include "config.h"
#include "server.h"

int main(int argc, char *argv[])
{
    struct http_server *http_server = malloc(sizeof(struct http_server));

    http_server->root = (argc > 1) ? argv[1] : DEFAULT_ROOT;
    http_server->port = (argc > 2) ? atoi(argv[2]) : DEFAULT_PORT;
    http_server->server_socket = INVALID_SOCKET;

    server_init(http_server);
    server_run(http_server);
    server_close(http_server);

    free(http_server);
    return 0;
}