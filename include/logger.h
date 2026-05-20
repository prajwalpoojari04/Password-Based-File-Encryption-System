#ifndef LOGGER_H
#define LOGGER_H

void write_log(const char *message);

void write_detailed_log(const char *action,
                        const char *filename);

#endif