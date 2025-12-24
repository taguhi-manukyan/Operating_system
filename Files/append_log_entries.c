#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>

#define MAX_LINE 1024

int main() {
/*
    Fixed filename: “log.txt”.
    Open with O_WRONLY|O_CREAT|O_APPEND (0644).
    Read up to one line from standard input using read(0, …). Do not use fgets/gets.
    Prepend “PID=<pid>: ” to the line (getpid()) and write the result followed by a newline if not present.

    After writing, obtain and print the new file position by calling lseek(fd, 0, SEEK_CUR). Explain in a comment why SEEK_CUR still returns a growing offset even with O_APPEND.
*/
    	int fd;
    char buffer[MAX_LINE];
    ssize_t bytes_read;

    fd = open("log.txt",O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd==-1) {
        perror("Error on opening file");
        exit(1);
    }

    write(1, "Enter a line: ", 14);

    bytes_read = read(0, buffer, MAX_LINE - 1);
    if (bytes_read == -1) {
        perror("Error reading input");
        close(fd);
        exit(1);
    }
    buffer[bytes_read] = '\0';

    if (buffer[bytes_read-1] == '\n') {
        buffer[bytes_read-1] = '\0';
    }

    char output[MAX_LINE + 50];
    snprintf(output, sizeof(output), "PID=%d: %s\n", getpid(), buffer);

    ssize_t bytes_written = write(fd, output, strlen(output));
    if (bytes_written == -1) {
        perror("Error on writing to file");
        close(fd);
        exit(1);
    }

    off_t pos = lseek(fd, 0, SEEK_CUR);
    if (pos == -1) {
        perror("Error using lseek");
        close(fd);
        exit(1);
    }

    printf("New file position: %ld\n", (long)pos);

    close(fd);
    return 0;
}

