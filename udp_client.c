#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string.h>

int main(void)
{
    int client_fd;
    struct sockaddr_in server_address = {0};

    client_fd = socket(AF_INET, SOCK_DGRAM, 0);

    if (client_fd == -1) {
        perror("socket");
        return 1;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9091);

    if (inet_pton(AF_INET, "127.0.0.1",
                  &server_address.sin_addr) != 1) {
        fprintf(stderr, "Invalid server address\n");
        close(client_fd);
        return 1;
    }

    while(1)
    { 
        char msg[1024];

        printf("Enter message: ");
        fgets(msg, sizeof(msg), stdin);
        msg[strcspn(msg, "\n")] = '\0';

         if (strcmp(msg, "exit") == 0)
        {break;}

        ssize_t n = sendto(client_fd, msg, strlen(msg), 0,
                        (struct sockaddr *)&server_address,
                        sizeof(server_address));

       

        if (n == -1) {
            perror("sendto");
            close(client_fd);
            return 1;
        }

        printf("Sent %zd bytes to server\n", n);

        char response[1024];
        ssize_t received = recvfrom(client_fd, response, sizeof(response) - 1, 0, NULL, NULL);

        if (received == -1) {
            perror("recvfrom");
            close(client_fd);
            return 1;
        }

        response[received] = '\0';
        printf("Server replied: %s\n", response);

    }
    
    close(client_fd);

    return 0;
}
