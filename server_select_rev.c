#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define MAX_CLIENTS 10

int clients[MAX_CLIENTS] = {0};

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in address = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == -1){perror("socket"); return 1;}

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;

    address.sin_port = htons(9090);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if(listen(server_fd, 5) == -1){
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("select server waiting for clients ...\n");

    while(1)
    {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(server_fd, &readfds);

        int max_fd = server_fd;
        for(int i = 0; i < MAX_CLIENTS; i++)
        {
            if (clients[i] > 0)
            {
                FD_SET(clients[i], &readfds);

                if(clients[i] > max_fd)
                {
                    max_fd = clients[i];
                }
            }
        }

        int activity = select(max_fd + 1, &readfds, NULL, NULL, NULL);
        if(activity == -1 ){perror("select"); break;}

        if(FD_ISSET(server_fd, &readfds))
        {
            client_fd = accept(server_fd, NULL, NULL);
            if(client_fd == -1){perror("accept"); continue;}

            int stored = 0;
            for(int i = 0; i < MAX_CLIENTS; i++)
            {
                
                if (clients[i] == 0)
                {
                    clients[i] = client_fd;
                    stored = 1;
                    break;
                }                
            }

            if(!stored){
                printf("max clients reached\n");
                close(client_fd);
            }
            else{
                printf("New client connected!\n");
            }
        }

        for(int i = 0 ; i < MAX_CLIENTS; i++)
        {
            if(clients[i] > 0 && FD_ISSET(clients[i], &readfds))
            {
                char buffer[1024];
                ssize_t n = read(clients[i], &buffer, sizeof(buffer) - 1);
                if (n == 0){
                    printf("Client disconnected");
                    close(clients[i]);
                    clients[i] = 0;
                }
                else if(n == -1)
                {
                    perror("read");
                    close(clients[i]);
                    clients[i] = 0;

                }
                else{
                    buffer[n] = '\0';
                    printf("client says: %s\n", buffer);
                }

            }
        }
    }

    

    return  0;
}