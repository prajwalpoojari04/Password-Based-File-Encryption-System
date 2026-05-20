#include <stdio.h>
#include <time.h>
#include <unistd.h>

#include "../include/logger.h"

void write_log(const char *message)
{
    FILE *log = fopen("logs/activity.log", "a");

    if(log == NULL)
    {
        return;
    }

    time_t now;

    time(&now);

    fprintf(log,
            "%s : %s\n",
            ctime(&now),
            message);

    fclose(log);
}

void write_detailed_log(const char *action,
                        const char *filename)
{
    FILE *log = fopen("logs/activity.log", "a");

    if(log == NULL)
    {
        return;
    }

    time_t now;

    time(&now);

    struct tm *time_info =
        localtime(&now);

    char timestamp[100];

    strftime(timestamp,
             sizeof(timestamp),
             "%Y-%m-%d %H:%M:%S",
             time_info);

    uid_t uid = getuid();

    fprintf(log,
            "[%s] %s | File: %s | UID: %d\n",
            timestamp,
            action,
            filename,
            uid);

    fclose(log);
}