#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();  

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } 
        
    else if (pid == 0) {
        char message[] = "Hello from Child Process using write system call!\n";
        write(1, message, sizeof(message) - 1);  
        exit(EXIT_SUCCESS); 
    } 
    else {
        wait(NULL);
        char buffer[100];
        int fd = open("example.txt", O_RDONLY); 
        if (fd < 0) {
           char err[] = "Parent: Could not open example.txt (file missing?)\n";
            write(2, err, sizeof(err) - 1);
            exit(EXIT_FAILURE);
        }
        ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1); 

        
        if (bytesRead >= 0) {
            buffer[bytesRead] = '\0'; 
            printf("\nParent read from file: %s", buffer);
        }

        close(fd);  
    }

    return 0;
}
