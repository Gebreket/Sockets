#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>

volatile sig_atomic_t running = 1;

void handle_sigint(int sig){
    (void)sig;
    running = 0;
}

void handle_sigchld(int sig){
    
    (void)sig;

    while (waitpid(-1, NULL, WNOHANG) > 0){

    }  
}

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in address = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(9090);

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

    // Automatically reap terminated child processes.
    //signal(SIGCHLD, SIG_IGN);

    struct sigaction sa = {0};
    sa.sa_handler = handle_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;

    if(sigaction(SIGCHLD, &sa, NULL) == -1){
        perror("sigaction");
        close(server_fd);
        return 1;
    }

    signal(SIGCHLD, handle_sigchld);


    printf("Server waiting for clients...\n");

    struct sigaction sa_int = {0};
    sa_int.sa_handler = handle_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;

    if(sigaction(SIGINT, &sa_int, NULL) == -1){
        perror("sigaction SIGINT");
        close(server_fd);
        return 1;
    }

    while (running) {
        client_fd = accept(server_fd, NULL, NULL);

        if (client_fd == -1) {
            if(!running){
                break;
            }
            perror("accept");
            continue;
        }

        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            close(client_fd);
            continue;
        }

        if (pid == 0) {
            // CHILD PROCESS
            close(server_fd);

            printf("Child process %d handling client\n", getpid());

            char buffer[1024];

            ssize_t n = read(client_fd, buffer, sizeof(buffer) - 1);

            if (n > 0) {
                buffer[n] = '\0';
                printf("Client says: %s\n", buffer);

                const char *reply = "Hello from child!";
                write(client_fd, reply, strlen(reply));
            }

            close(client_fd);
            exit(0);
        }

        // PARENT PROCESS
        close(client_fd);
        printf("Parent created child PID: %d\n", pid);
        
    }


    printf("\nShutting down server...\n");
    close(server_fd);
    printf("Server stopped.\n");
    return 0;

}
