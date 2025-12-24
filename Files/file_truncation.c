#include <stdio.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include <inttypes.h>

int main(void) {
/*
    Use the fixed filename “data.txt”.
    Open/create it with O_WRONLY|O_CREAT|O_TRUNC (0644) and write the ASCII text: ABCDEFGHIJKLMNOPQRSTUVWXYZ (26 bytes). Close.
    Reopen with O_RDWR. Print the current size (by lseek(fd, 0, SEEK_END)).
    Truncate the file to the first 10 bytes using ftruncate.
    Print the new size (again via lseek).
    Rewind (lseek to 0) and read the remaining content, then print it to stdout.
*/

    int fd = open("data.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd==-1) {
        perror("Error on file opening");
        exit(1);
    }

    char ASCII[27] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    if (write(fd, ASCII, 26) != 26) {
        perror("Error on file writing");
        close(fd);
        exit(1);
    }
    close(fd);

    fd = open("data.txt", O_RDWR);
    if (fd== -1) {
        perror("Error on reopening file");
        exit(1);
    }

    off_t size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("Error on seeking end");
        close(fd);
        exit(1);
    }
    printf("Current size: %ld bytes\n",(long)size);

    if (ftruncate(fd, 10) == -1) {
        perror("Error on truncating file");
        close(fd);
        exit(1);
    }

    off_t new_size = lseek(fd, 0, SEEK_END);
    printf("New size after truncation: %ld bytes\n", (long)new_size);

    lseek(fd, 0,SEEK_SET);
    char buffer[11];
    ssize_t bytes_read = read(fd, buffer, 10);
    if (bytes_read == -1) {
        perror("Error on reading file");
        close(fd);
        exit(1);
    }
    buffer[bytes_read] = '\0';

    printf("Remaining: %s\n", buffer);

    close(fd);
    return 0;
}

