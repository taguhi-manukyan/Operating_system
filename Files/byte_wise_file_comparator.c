#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#define BUF_SIZE 1024
int main() {
/*
    Prompt the user for the first file path, then the second file path.
    Open both read-only.
    Read both in fixed-size chunks and compare byte-by-byte.
    If a difference is found, print: “Files differ at byte N” (0-based index) and exit with non-zero code.
    If one file ends earlier but all preceding bytes matched, report the first differing byte as the end position of the shorter file.

    If no difference is found and sizes are equal, print: “Files are identical”.
*/
    char file1_path[256];
    char file2_path[256];
    int fd1;
    int fd2;
    char buf1[BUF_SIZE];
    char buf2[BUF_SIZE];
    ssize_t n1;
    ssize_t n2;
    ssize_t total_bytes = 0;

    printf("Enter first file path: ");
    if (!fgets(file1_path, sizeof(file1_path), stdin)) {
        perror("fgets failed");
        exit(1);
    }
    printf("Enter second file path: ");
    if (!fgets(file2_path, sizeof(file2_path), stdin)) {
        perror("fgets failed");
        exit(1);
    }

    file1_path[strcspn(file1_path,"\n")]=0;
    file2_path[strcspn(file2_path,"\n")]=0;

    fd1 = open(file1_path, O_RDONLY);
    if (fd1==-1) {
	    perror("open file1 failed");
	    exit(1);
    }
    fd2 = open(file2_path, O_RDONLY);
    if (fd2== -1) {
	    perror("open file2 failed");
	    close(fd1);
	    exit(1);
    }

    while (1) {
        n1 = read(fd1, buf1, BUF_SIZE);
        if (n1<0) {
	       	perror("read file1 failed");
	       	close(fd1);
	       	close(fd2);
	       	exit(1);
       	}
        n2 = read(fd2, buf2, BUF_SIZE);
        if (n2 < 0) {
	       	perror("read file2 failed");
	       	close(fd1);
	       	close(fd2);
	       	exit(1);
       	}

        ssize_t min_bytes;
        if (n1 < n2) {
            min_bytes = n1;
        } else {
            min_bytes = n2;
        }

        for (ssize_t i = 0; i<min_bytes; i++) {
            if (buf1[i] != buf2[i]) {
                printf("Files differ at byte %zd\n", total_bytes + i);
                close(fd1);
                close(fd2);
                return 1;
            }
        }

        total_bytes += min_bytes;

        if (n1 != n2) {
            printf("Files differ at byte %zd\n", total_bytes);
            close(fd1);
            close(fd2);
            return 1;
        }

        if (n1 == 0 && n2 == 0){
	       	break;
	}
    }

    printf("Files are identical\n");
    close(fd1);
    close(fd2);
    return 0;
}

