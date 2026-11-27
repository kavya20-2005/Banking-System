#include "banking.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

void read_line(const char *prompt, char *buffer, int size)
{
    int ch;
    size_t len;

    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* discard extra characters */
        }
        printf("Input was too long. Please enter it again.\n");
        buffer[0] = '\0';
    }
}

int read_int(const char *prompt)
{
    char line[100];
    char *end;
    long value;

    while (1) {
        read_line(prompt, line, sizeof(line));
        if (line[0] == '\0') {
            printf("Please enter a valid number.\n");
            continue;
        }

        errno = 0;
        value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (errno == 0 && end != line && *end == '\0' &&
            value >= -2147483647L && value <= 2147483647L) {
            return (int)value;
        }

        printf("Invalid number. Try again.\n");
    }
}

double read_amount(const char *prompt)
{
    char line[100];
    char *end;
    double value;

    while (1) {
        read_line(prompt, line, sizeof(line));
        if (line[0] == '\0') {
            printf("Please enter a valid amount.\n");
            continue;
        }

        errno = 0;
        value = strtod(line, &end);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (errno == 0 && end != line && *end == '\0' &&
            value > 0.0 && value <= 1000000000.0) {
            return value;
        }

        printf("Enter a positive valid amount.\n");
    }
}

void get_current_date(char *buffer, int size)
{
    time_t now = time(NULL);
    struct tm *current = localtime(&now);

    if (current != NULL) {
        strftime(buffer, (size_t)size, "%d-%m-%Y %H:%M:%S", current);
    } else {
        snprintf(buffer, (size_t)size, "Date unavailable");
    }
}

