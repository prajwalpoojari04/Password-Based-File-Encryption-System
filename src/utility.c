#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <time.h>

#include "../include/utility.h"

void clear_screen()
{
    system("clear");
}

void loading_animation()
{
    printf("Processing");

    fflush(stdout);

    for(int i = 0; i < 5; i++)
    {
        printf(".");
        fflush(stdout);
        sleep(1);
    }

    printf("\n");
}

int check_password_strength(const char *password)
{
    int length = strlen(password);

    int has_upper = 0;
    int has_lower = 0;
    int has_digit = 0;
    int has_special = 0;

    if(length < 8)
    {
        return 0;
    }

    for(int i = 0; i < length; i++)
    {
        if(isupper(password[i]))
        {
            has_upper = 1;
        }

        else if(islower(password[i]))
        {
            has_lower = 1;
        }

        else if(isdigit(password[i]))
        {
            has_digit = 1;
        }

        else
        {
            has_special = 1;
        }
    }

    return has_upper &&
           has_lower &&
           has_digit &&
           has_special;
}

void display_file_metadata(const char *filename)
{
    struct stat file_stat;

    if(stat(filename, &file_stat) == 0)
    {
        printf("\n========== FILE METADATA ==========\n");

        printf("File: %s\n", filename);

        printf("File Size: %ld bytes\n",
               file_stat.st_size);

        printf("User ID: %d\n",
               file_stat.st_uid);

        printf("Permissions: %o\n",
               file_stat.st_mode & 0777);

        printf("Last Modified: %s",
               ctime(&file_stat.st_mtime));

        printf("===================================\n\n");
    }

    else
    {
        printf("Unable to retrieve file metadata\n");
    }
}