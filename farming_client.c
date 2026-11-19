#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void)
{
    int client_fd;
    struct sockaddr_in server_address = {0};

    // Create a TCP socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (client_fd == -1) {
        perror("socket");
        return 1;
    }

    // Configure server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9092);

    if (inet_pton(AF_INET, "127.0.0.1",
              &server_address.sin_addr) != 1) {
    fprintf(stderr, "Invalid server address\n");
    close(client_fd);
    return 1;
    }
    
    if (connect(client_fd, (struct sockaddr *)&server_address,
                sizeof(server_address)) == -1) {
        perror("connect");
        close(client_fd);
        return 1;
    }

    printf("Connected to server!\n");


   while (1)
    {
        printf("Enter message: ");

        char buffer[1024];

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            break;

        buffer[strcspn(buffer, "\n")] = '\0';

        if (strcmp(buffer, "exit") == 0)
            break;

        strcat(buffer, "\n");

        ssize_t n = write(client_fd, buffer, strlen(buffer));

        if (n == -1) {
            perror("write");
            break;
    }
    }
    
    
    // write(client_fd, "Hello\n", 6);
    // write(client_fd, "World\n", 6);

    close(client_fd);

}