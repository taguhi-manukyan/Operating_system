#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>

#define ONE_MIB (1024 * 1024)

int main() {
/*Fixed filename: “sparse.bin”.
Open/create with O_WRONLY|O_CREAT|O_TRUNC (0644).
Write the bytes “START”.
Use lseek to skip forward by 1 MiB from the current position (1024*1024). Do not write zeros manually.
Write the bytes “END”. Close the file.
Reopen read-only, seek to end, and print the apparent file size (should be >= 1,048,581 bytes).

Add a code comment explaining why disk usage (du) is much smaller than the apparent size.
*/
    	int fd;
    off_t offset;

    fd = open("sparse.bin",O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd ==-1) {
        perror("Error on opening file");
        exit(1);
    }

    if (write(fd,"START", 5) != 5) {
        perror("Error on  writing START");
        close(fd);
        exit(1);
    }

    offset = lseek(fd,ONE_MIB,SEEK_CUR);
    if (offset == -1) {
        perror("Error on seeking");
        close(fd);
        exit(1);
    }

    if (write(fd, "END",3) != 3) {
        perror("Error on writing END");
        close(fd);
        exit(1);
    }

    close(fd);

    fd = open("sparse.bin", O_RDONLY);
    if (fd == -1) {
        perror("Error on reopening file");
        exit(1);
    }

    offset = lseek(fd, 0, SEEK_END);
    if (offset == -1) {
        perror("Error on seeking to end");
        close(fd);
        exit(1);
    }

    printf("Apparent file size: %ld bytes\n", (long)offset);
    close(fd);

    return 0;
}

