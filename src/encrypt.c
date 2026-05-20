#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

#include "../include/encrypt.h"
#include "../include/logger.h"
#include "../include/hash.h"

#define HEADER "SECURE"

void encrypt_file(const char *input_file,
                  const char *output_file,
                  const char *password)
{
    int input_fd;
    int output_fd;

    char buffer;

    int bytes_read;

    char hashed_password[65];

    sha256(password, hashed_password);
    

    int key_length = strlen(hashed_password);

    int index = 0;

    input_fd = open(input_file, O_RDONLY);

    if(input_fd < 0)
    {
        printf("Error opening input file\n");

        return;
    }

    output_fd = open(output_file,
                     O_WRONLY | O_CREAT | O_TRUNC,
                     0600);

    if(output_fd < 0)
    {
        printf("Error creating encrypted file\n");

        close(input_fd);

        return;
    }

    // Encrypt and write secure header

    for(int i = 0; i < strlen(HEADER); i++)
    {
        char ch =
            HEADER[i] ^
            hashed_password[i % key_length];

        write(output_fd, &ch, 1);
    }

    // Encrypt actual file contents

    while((bytes_read = read(input_fd,
                             &buffer,
                             1)) > 0)
    {
        buffer =
            buffer ^
            hashed_password[index % key_length];

        write(output_fd, &buffer, 1);

        index++;
    }

    close(input_fd);

    close(output_fd);

    chmod(output_file, 0600);

    write_detailed_log("ENCRYPTION SUCCESS",
                   input_file);
    printf("File encrypted successfully\n");
}