# HTTP-C
A simple (very) HTTP server written in C, built in a single day to learn about Windows sockets.

This is not a project made to be used anywhere near production. I still use it for local HTML / JavaScript work but you shouldn't rely on it.

If you need a simple HTTP server you should probably do `ruby -run -e httpd ./www -p 8080` instead, but here it is if you're curious.

## What I learned building this
- Winsock2 — sockets, bind, listen, accept, recv, send
- The HTTP/1.1 protocol — parsing raw requests, building responses
- MIME types and Content-Type headers
- Reading and serving binary files with fread
- Endianness and why htons() matters
- String manipulation in C — strstr, strncpy, strchr, sscanf

## Requirements
- Windows
- MinGW-w64 / GCC
- Make

## Build
```
make          # debug build
make release  # optimized build
```

## Usage
```
./build/bin/http-c.exe ./www 8080
```

Then open `http://localhost:8080` in your browser.

Default values if no arguments are provided: `./www` and port `8080`.

## Project structure
```
http-c/
├── src/
│   ├── main.c       # entry point, argument parsing
│   ├── server.c     # server logic, HTTP parsing, file serving
│   ├── server.h
├── www/             # static files served by default
└── Makefile
```