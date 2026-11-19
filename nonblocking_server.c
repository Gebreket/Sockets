#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in server_addres = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1) {perror("socket"); return 1;}

    server_addres.sin_family = AF_INET;
    server_addres.sin_addr.s_addr = INADDR_ANY;
    server_addres.sin_port = htons(9092);

    if (bind(server_fd, (struct sockaddr *)&server_addres, 
        sizeof(server_addres)) == -1){
            perror("bind");
            return 1;
    }

    if(listen(server_fd, 5) == -1) {perror("listen"); return 1;}

    printf("waiting forr client ...\n");

    client_fd = accept(server_fd, NULL, NULL);

    if(client_fd == -1){perror("accept"); return 1;}

    int flags = fcntl(client_fd, F_GETFL, 0);
    if (flags == -1){perror("fcntl F_GETFL"); return 1;}

    if (fcntl(client_fd, F_SETFL, flags | O_NONBLOCK) == -1){
        perror("fcntl F_SETFL");
        return 1;
    }

    printf("Socket is now non-blocking.\n");
    char buffer[1024];

    while(1){
        ssize_t n = read(client_fd, buffer, sizeof(buffer) - 1);

        if (n > 0){
            buffer[n] = '\0';
            printf("Client says: %s", buffer);
        }

        else if (n == 0){
            printf("Client disconnected.\n");
            break;
        }

        else if (errno == EAGAIN || errno == EWOULDBLOCK){
            printf("No data availiable. Continue ...\n");
            sleep(2);
        }
        else
        {
            perror("read");
            break;
        }
    }

    close(client_fd);
    close(server_fd);

    return 0;

}