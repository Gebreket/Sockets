
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string.h>

int main(void)
{
    int server_fd;
    struct sockaddr_in address = {0};

    server_fd = socket(AF_INET, SOCK_DGRAM, 0);

    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(9091);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == -1) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    while(1)
    {
        char buffer[1024];
        struct sockaddr_in client_address = {0};
        socklen_t len = sizeof(client_address);

        ssize_t n = recvfrom(server_fd, buffer, sizeof(buffer) - 1, 0,
                            (struct sockaddr *)&client_address, &len);

        if (n == -1) {
            perror("recvfrom");
            close(server_fd);
            return 1;
        }

        buffer[n] = '\0';

        printf("Client %s:%d says: %s\n",
            inet_ntoa(client_address.sin_addr),
            ntohs(client_address.sin_port),
            buffer);

        const char *response = "Message received!";

        ssize_t m = sendto(server_fd, response, strlen(response), 0,
        (struct sockaddr *)&client_address, len);


        if (m == -1) {
            perror("sendto");
            close(server_fd);
            return 1;
        }

        printf("Reply sent to client\n");

        //printf("Sent %s back to client\n", buffer);

    }

    close(server_fd);
    return 0;
}
