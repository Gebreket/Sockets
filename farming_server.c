
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in address = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(9092);

    if (bind(server_fd, (struct sockaddr *)&address,
             sizeof(address)) == -1) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("Server waiting for client...\n");

    client_fd = accept(server_fd, NULL, NULL);

    if (client_fd == -1) {
        perror("accept");
        close(server_fd);
        return 1;
    }

    char buffer[1024];
    char message[1024];
    size_t used = 0;

    while (1) {
        ssize_t n = read(client_fd, buffer, sizeof(buffer));

        if (n == 0)
            break;

        if (n == -1) {
            perror("read");
            break;
        }

        for (ssize_t i = 0; i < n; i++) {
            if (buffer[i] == '\n') {
                message[used] = '\0';
                printf("Complete message: %s\n", message);
                used = 0;
            } else if (used < sizeof(message) - 1) {
                message[used++] = buffer[i];
            }
        }
    }

    close(client_fd);
    close(server_fd);

    return 0;
}
