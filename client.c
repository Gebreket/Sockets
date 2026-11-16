
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void)
{
    int sockfd;
    struct sockaddr_in server_address;
    char buffer[1024] = {0};

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Configure server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9090);

    inet_pton(AF_INET, "127.0.0.1",
              &server_address.sin_addr);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_address,
                sizeof(server_address)) == -1) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    printf("Connected to server!\n");

    // Send a message
    const char *message = "Hello Server!";
    write(sockfd, message, strlen(message));

    // Receive the response
    ssize_t n = read(sockfd, buffer, sizeof(buffer) - 1);

    if (n > 0) {
        buffer[n] = '\0';
        printf("Server says: %s\n", buffer);
    }

    close(sockfd);

    return 0;
}
