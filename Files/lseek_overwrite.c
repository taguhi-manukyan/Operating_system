#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>

#define MAX_FILE_SIZE 1024

int main() {
/*
    Fixed filename: “numbers.txt”.
    Create/truncate and write the lines: “1\n” through “10\n”. Close.
    Reopen with O_RDWR. You must compute the byte offset of the start of line 4 by scanning the file (read and count newlines), then use lseek to position there.
    Overwrite the 4th line’s number with “100” and ensure the line still ends with ‘\n’. If the new text length differs (e.g., “4\n” → “100\n”), you must shift the subsequent content correctly. Implement either:
    a) Read the remainder into memory, lseek back, write “100\n”, then write the remainder; or
    b) Create a temporary file and reconstruct.

    Print the final file content to stdout at the end for verification.
*/
    int fd;
    char buffer[MAX_FILE_SIZE];
    ssize_t bytes_read;
    off_t offset = 0;
    int line_count = 0;

    fd = open("numbers.txt",O_WRONLY | O_CREAT | O_TRUNC,0644);
    if (fd == -1) { 
	    perror("open failed");
	    exit(1);
    }

    for (int i = 1; i<=10; i++) {
        char line[16];
        int len = snprintf(line, sizeof(line), "%d\n", i);
        if (write(fd, line, len) != len) {
	       	perror("write failed");
	       	close(fd);
	       	exit(1); }
    }
    close(fd);

    fd = open("numbers.txt", O_RDWR);
    if (fd == -1) {
	    perror("open failed");
	    exit(1);
    }

    bytes_read = read(fd, buffer,MAX_FILE_SIZE);
    if (bytes_read == -1) {
	    perror("read failed");
	    close(fd);
	    exit(1);
    }

    for (ssize_t i = 0; i < bytes_read; i++) {
        if (line_count == 3) {
            offset = i;
            break;
        }
        if (buffer[i] == '\n') line_count++;
    }

    off_t remainder_size = bytes_read - offset;
    char *remainder = malloc(remainder_size);
    if (remainder == NULL) {
	    perror("Malloc failed");
	    close(fd);
	    exit(1); 
    }
    memcpy(remainder, buffer + offset, remainder_size);

    if (lseek(fd, offset, SEEK_SET) == -1) { 
	    perror("lseek failed");
	    free(remainder);
	    close(fd); 
	    exit(1);
    }

    char *new_line = "100\n";
    if (write(fd, new_line, strlen(new_line)) != (ssize_t)strlen(new_line)) {
	    perror("write failed");
	    free(remainder);
	    close(fd); 
	    exit(1);
    }

    if (write(fd, remainder + 2, remainder_size - 2) != remainder_size - 2) {
	    perror("write remainder");
	    free(remainder);
	    close(fd);
	    exit(1);
    }
    free(remainder);
    close(fd);

    fd = open("numbers.txt", O_RDONLY);
    if (fd == -1) {
	    perror("open failed");
	    exit(1);
    }
    while ((bytes_read = read(fd, buffer, MAX_FILE_SIZE)) > 0) {
        if (write(1, buffer, bytes_read) != bytes_read) {
	       	perror("stdout write failed");
	       	close(fd);
	       	exit(1);
       	}
    }
    close(fd);

    return 0;
}

