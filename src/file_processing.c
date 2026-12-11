#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <errno.h>
#include "file_processing.h"

int read_line(FILE *stream, char *line, int size)
{
    int c;
    if (!fgets(line, size, stream))
        return ferror(stream) ? -2 : 0;
    if (strchr(line, '\n') == NULL && !feof(stream)) {
        c = fgetc(stream);
        if (c != '\n' && c != EOF) {
            while ((c = fgetc(stream)) != '\n' && c != EOF) { }
            return ferror(stream) ? -2 : -1;
        }
        if (ferror(stream)) return -2;
    }
    line[strcspn(line, "\r\n")] = '\0';
    return 1;
}

/* Одна десятичная точка или запятая, посторонние символы запрещены. */
static int parse_number(char *line, double *value)
{
    char *end;
    char *comma = strchr(line, ',');
    if (comma != NULL) {
        if (strchr(comma + 1, ',') || strchr(line, '.')) return 0;
        *comma = '.';
    }
    errno = 0;
    *value = strtod(line, &end);
    if (end == line || errno == ERANGE || !isfinite(*value)) return 0;
    while (isspace((unsigned char)*end)) ++end;
    return *end == '\0';
}

int read_x(FILE *stream, double *x)
{
    char line[256];
    int status = read_line(stream, line, sizeof line);
    if (status == 0 || status == -2) return status;
    if (status == -1 || !parse_number(line, x)) return -1;
    return 1;
}

int process_stream(const char *filename)
{
    (void)filename;
    return NOT_IMPLEMENTED;
}

int calculate_statistics(void)
{
    return NOT_IMPLEMENTED;
}
