#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

#include "../include/decrypt.h"
#include "../include/logger.h"
#include "../include/hash.h"

#define HEADER "SECURE"

void decrypt_file(const char *input_file,
                  const char *output_file,
                  const char *password)
{
    int input_fd;
    int output_fd;

    char buffer;

    int bytes_read;

    char hashed_password[65];

    // Generate SHA-256 hash

    sha256(password, hashed_password);

    // DEBUG: Display generated hash

    int key_length = strlen(hashed_password);

    int index = 0;

    char decrypted_header[10];

    input_fd = open(input_file, O_RDONLY);

    if(input_fd < 0)
    {
        printf("Error opening encrypted file\n");

        return;
    }

    // Verify encrypted header

    for(int i = 0; i < strlen(HEADER); i++)
    {
        read(input_fd, &buffer, 1);

        decrypted_header[i] =
            buffer ^
            hashed_password[i % key_length];
    }

    decrypted_header[strlen(HEADER)] = '\0';

    // Wrong password detection

    if(strcmp(decrypted_header, HEADER) != 0)
    {
        printf("Incorrect password\n");

    write_detailed_log("WRONG PASSWORD",
                   input_file);
        close(input_fd);

        return;
    }

    output_fd = open(output_file,
                     O_WRONLY | O_CREAT | O_TRUNC,
                     0600);

    if(output_fd < 0)
    {
        printf("Error creating decrypted file\n");

        close(input_fd);

        return;
    }

    // Decrypt actual file content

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

    write_detailed_log("DECRYPTION SUCCESS",
                   input_file);

    printf("File decrypted successfully\n");
}