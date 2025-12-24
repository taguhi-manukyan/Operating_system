#include <stdio.h>
#include <limits.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#define BUFFER_SIZE 4096
int main(){
/*
    At the start, prompt the user (via standard input) to type the source file path, then the destination file path
    Open the source for reading (O_RDONLY). Open/create the destination with O_WRONLY|O_CREAT|O_TRUNC and mode 0644.
    Repeatedly read from source and write to destination until EOF (read returns 0).
    Count and print the total number of bytes copied.

    Print an error if any system call fails.
*/
	printf("Print source file path: ");
	char source_path [BUFFER_SIZE];
	scanf("%s", source_path);
	
	int source_fl = open(source_path, O_RDONLY);
	if(source_fl==-1){
		perror("Error on source file oppening ");
		exit(1);
	}

	printf("Print destination file path: ");
        char destination_path[BUFFER_SIZE];
        scanf("%s", destination_path);
	
	int destination_fl = open(destination_path, O_WRONLY|O_CREAT|O_TRUNC, 0644);
	if(destination_fl==-1){
                perror("Error on destination file oppening ");
                exit(1);
        }

	
	char buffer[BUFFER_SIZE];
	ssize_t bytes_read;
        ssize_t bytes_written;
	ssize_t total_bytes = 0;

	while((bytes_read = read(source_fl, buffer, sizeof(buffer))) > 0){
		bytes_written = write(destination_fl, buffer, bytes_read);
		if(bytes_read != bytes_written){
			perror("Fail to write the file ");
			close(source_fl);
			close(destination_fl);
			exit(1);
		}
		total_bytes += bytes_written;
	}

	if(bytes_read<0){
		perror("Fail to read file");
	}
	
	printf("Total number of bytes copied: %zd\n", total_bytes);
	close(source_fl);
        close(destination_fl);

		
	return 0;
}
