#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
/*
    Prompt the user to enter a path to an existing text file.
    Open it read-only. Determine file size with lseek(fd, 0, SEEK_END).
    Starting from the last byte, repeatedly: lseek to the target position, read 1 byte, write that byte to standard output.
    After finishing, write a newline.

    Handle empty files (print just a newline).
*/
    	char path[256];
    printf("Write path to an existing file: ");
    scanf("%255s", path);

    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        exit(1);
    }

    off_t size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("Error seeking end");
        close(fd);
        exit(1);
    }

    if (size == 0) {
        close(fd);
        return 0;
    }

    char ch;
    for (off_t i = size - 1; i >= 0; i--) {
        if (lseek(fd, i, SEEK_SET) == -1) {
            perror("Error on seeking position");
            close(fd);
            exit(1);
        }
        if (read(fd, &ch, 1) != 1) {
            perror("Error on reading file");
            close(fd);
            exit(1);
        }

        write(STDOUT_FILENO, &ch, 1);
    }

    write(STDOUT_FILENO, "\n", 1);
    close(fd);
    return 0;
}

