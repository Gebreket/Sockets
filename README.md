# Sockets

Building sockets with C — a learning repository exploring socket programming fundamentals and different server architectures from scratch.

## Overview

This repository progresses through core networking concepts in C, starting from basic single-client setups to handling multiple clients with different concurrency models, framing, and UDP.

## Files

### Basic TCP
- `client.c` / `server.c` — Basic client-server setup (evolved from single-client sequential handling to a `fork()`-based server).

### Framing
- `farming_client.c` / `farming_server.c` — Message framing implementation (using `fgets` on the client side).

### UDP
- `udp_client.c` / `udp_server.c` — Basic UDP client and server with message framing.

### Server Architectures & Concurrency
- `server_fork.c` — Multi-process server using `fork()`.
- `server_select.c` / `server_select_rev.c` — I/O multiplexing using `select()` (and a revised version).
- `nonblocking_server.c` — Non-blocking server using `fcntl()`.

*(Compiled binaries are also currently included alongside their `.c` source files.)*

## How to Compile & Run

Compile any source file using `gcc`:

```bash
gcc server_select_rev.c -o server_select_rev
./server_select_rev
