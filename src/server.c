#include "server.h"

#include <stdio.h>

int server_init(struct http_server *http_server)
{
    //----------------------
    // Initialize Winsock.
    int iResult = WSAStartup(MAKEWORD(2, 2), &http_server->wsa_data);
    if (iResult != NO_ERROR)
    {
        printf("WSAStartup failed with error: %d\n", iResult);
        goto err_wsa;
    }

    //----------------------
    // Create a SOCKET for listening for
    // incoming connection requests.
    http_server->server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (http_server->server_socket == INVALID_SOCKET)
    {
        printf("socket failed with error: %d\n", WSAGetLastError());
        goto err_wsa;
    }

    //----------------------
    // The SOCKADDR_IN structure specifies the address family,
    // IP address, and port for the socket that is being bound.
    http_server->server.sin_addr.s_addr = INADDR_ANY;
    http_server->server.sin_family = AF_INET;
    http_server->server.sin_port = htons(http_server->port);
    if (bind(http_server->server_socket, (SOCKADDR *)&http_server->server, sizeof(http_server->server)) == SOCKET_ERROR)
    {
        printf("bind failed with error: %d\n", WSAGetLastError());
        goto err_socket;
    }

    //----------------------
    // Listen for incoming connection requests.
    // on the created socket
    if (listen(http_server->server_socket, SOMAXCONN) == SOCKET_ERROR)
    {
        printf("listen failed with error: %d\n", WSAGetLastError());
        goto err_socket;
    }

    return 0;

err_socket:
    closesocket(http_server->server_socket);
err_wsa:
    WSACleanup();

    return 1;
}

int server_run(struct http_server *http_server)
{
    while (1)
    {
        //----------------------
        // Create a SOCKET for accepting incoming requests.
        SOCKET accept_socket;
        accept_socket = accept(http_server->server_socket, NULL, NULL);
        if (accept_socket == INVALID_SOCKET)
        {
            printf("accept failed with error: %d\n", WSAGetLastError());
            return 1;
        }

        //----------------------
        // Receive HTTP request
        char raw_request[4096];
        int received_size = recv(accept_socket, raw_request, sizeof(raw_request) - 1, 0);
        if (received_size == SOCKET_ERROR)
        {
            printf("recv failed with error: %d\n", WSAGetLastError());
            closesocket(accept_socket);
            return 1;
        }
        raw_request[received_size] = '\0';
        struct http_request request;

        http_request_parse(&request, raw_request);
        serve_file(accept_socket, request, http_server->root);
    }

    return 1;
}
const char *get_mime_type(const char *path)
{
    char *ext = strrchr(path, '.');

    if (strcmp(ext, ".html") == 0)
        return "text/html";
    if (strcmp(ext, ".css") == 0)
        return "text/css";
    if (strcmp(ext, ".js") == 0)
        return "application/javascript";
    if (strcmp(ext, ".png") == 0)
        return "image/png";

    return "application/octet-stream";
}
void serve_file(SOCKET sock, struct http_request request, const char *root)
{
    char requested_file[MAX_PATH];
    long eof_pos = 0;

    if (strcmp(request.path, "/") == 0)
    {
        snprintf(requested_file, sizeof(requested_file), "%s%sindex.html", root, request.path);
    }
    else
    {
        snprintf(requested_file, sizeof(requested_file), "%s%s", root, request.path);
    }

    FILE *html = NULL;
    html = fopen(requested_file, "rb");

    if (html == NULL)
    {
        char *body = "<h1>404 - Not Found</h1>";
        char headers[256];
        snprintf(headers, sizeof(headers),
                 "HTTP/1.1 404 Not Found\r\n"
                 "Content-Type: text/html\r\n"
                 "Connection: close\r\n"
                 "Content-Length: %zu\r\n"
                 "\r\n",
                 strlen(body));
        send(sock, headers, strlen(headers), 0);
        send(sock, body, strlen(body), 0);
        return;
    }

    fseek(html, 0, SEEK_END);
    eof_pos = ftell(html);
    fseek(html, 0, SEEK_SET);

    char file_buffer[8192];
    int bytes_read = 0;
    const char *mime = get_mime_type(requested_file);

    char headers[256];
    snprintf(headers, sizeof(headers),
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: %s\r\n"
             "Connection: close\r\n"
             "Content-Length: %ld\r\n"
             "\r\n",
             mime, eof_pos);

    send(sock, headers, strlen(headers), 0);
    while ((bytes_read = fread(file_buffer, 1, sizeof(file_buffer), html)) > 0)
    {
        send(sock, file_buffer, bytes_read, 0);
    }
}

void server_close(struct http_server *http_server)
{
    closesocket(http_server->server_socket);
    http_server->server_socket = INVALID_SOCKET;
    WSACleanup();
}

void http_request_parse(struct http_request *http_request, const char *raw)
{
    char *result = NULL;
    const char *current = raw;
    char line[MAX_PATH];
    char *header_split;

    while ((result = strstr(current, "\r\n")) != NULL)
    {
        strncpy(line, current, result - current);
        line[result - current] = '\0';
        current = result + 2;

        header_split = strchr(line, ':');
        if (header_split == NULL)
        {
            sscanf(line, "%s %s %s", http_request->method, http_request->path, http_request->version);

            continue;
        }

        char header_name[64];
        char header_value[256];
        strncpy(header_name, line, header_split - line);
        strncpy(header_value, header_split + 2, strlen(header_split + 2));
        header_name[header_split - line] = '\0';

        if (strcmp(header_name, "host") == 0)
        {
            strncpy(http_request->host, header_value, sizeof(http_request->host) - 1);
            http_request->host[sizeof(http_request->host) - 1] = '\0';
        }
        else if (strcmp(header_name, "Connection") == 0)
        {
            strncpy(http_request->connection, header_value, sizeof(http_request->connection) - 1);
            http_request->connection[sizeof(http_request->connection) - 1] = '\0';
        }
    }
}