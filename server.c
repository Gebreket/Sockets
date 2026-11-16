#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in address;
    char buffer[1024] = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(server_fd == -1){ perror("socket"); return 1;}

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(9090);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == -1){
        perror("bind");
        close(server_fd);
        return 1;
    }

    if(listen(server_fd, 5) == -1){
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("server waiting for a client ...\n");

    client_fd = accept(server_fd, NULL, NULL);

    if(client_fd == -1){
        perror("accept");
        close(server_fd);
        return 1;
    }

    printf("Client connected!\n");

    ssize_t n = read(client_fd, buffer, sizeof(buffer) - 1);
    if(n > 0){
        buffer[n] = '\0';
        printf("Client says: %s\n", buffer);

        const char *reply = "Client!";
        write(client_fd, reply, strlen(reply));
    }

    close(client_fd);
    close(server_fd);

    return 0;

}