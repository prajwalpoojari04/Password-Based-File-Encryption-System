#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "../include/encrypt.h"
#include "../include/decrypt.h"
#include "../include/logger.h"
#include "../include/utility.h"

void handle_signal(int sig)
{
    printf("\n\nCaught Interrupt Signal (%d)\n", sig);

    printf("Exiting Securely...\n");

    write_log("Program interrupted using Ctrl+C");

    exit(0);
}

int main()
{
    signal(SIGINT, handle_signal);

    int choice;

    char input_file[100];
    char output_file[100];

    char *password;

    while(1)
    {
        clear_screen();

        printf("\n");
        printf("=====================================\n");
        printf(" ADVANCED FILE ENCRYPTION SYSTEM\n");
        printf("=====================================\n");

        printf("1. Encrypt File\n");
        printf("2. Decrypt File\n");
        printf("3. Exit\n");

        printf("\nEnter choice: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:

                printf("\nEnter input file path: ");

                scanf("%s", input_file);

                display_file_metadata(input_file);

                printf("Enter encrypted output file: ");

                scanf("%s", output_file);

                password = getpass("Enter password: ");

if(!check_password_strength(password))
{
    printf("\nWeak password!\n");

    printf("Password must contain:\n");
    printf("- Minimum 8 characters\n");
    printf("- Uppercase letter\n");
    printf("- Lowercase letter\n");
    printf("- Digit\n");
    printf("- Special character\n");

    sleep(4);

    break;
}

                pid_t pid = fork();

if(pid == 0)
{
    printf("\nChild Process Started\n");

    printf("Child PID: %d\n", getpid());

    loading_animation();

    encrypt_file(input_file,
                 output_file,
                 password);

    printf("Encryption completed by child process\n");

    exit(0);
}

else if(pid > 0)
{
    wait(NULL);

    printf("\nParent Process Resumed\n");

    printf("Parent PID: %d\n", getpid());
}

else
{
    printf("Fork Failed\n");
}

                printf("\nPress ENTER to continue...");
                getchar();
                getchar();

                break;

            case 2:

                printf("\nEnter encrypted file path: ");

                scanf("%s", input_file);

                display_file_metadata(input_file);

                printf("Enter decrypted output file: ");

                scanf("%s", output_file);

                password = getpass("Enter password: ");

                pid_t pid2 = fork();

if(pid2 == 0)
{
    printf("\nChild Process Started\n");

    printf("Child PID: %d\n", getpid());

    loading_animation();

    decrypt_file(input_file,
                 output_file,
                 password);

    printf("Decryption completed by child process\n");

    exit(0);
}

else if(pid2 > 0)
{
    wait(NULL);

    printf("\nParent Process Resumed\n");

    printf("Parent PID: %d\n", getpid());
}

else
{
    printf("Fork Failed\n");
}

                printf("\nPress ENTER to continue...");
                getchar();
                getchar();

                break;

            case 3:

                write_log("Application exited");

                printf("\nThank you for using the system\n");

                exit(0);

            default:

                printf("Invalid choice\n");

                sleep(2);
        }
    }

    return 0;
}