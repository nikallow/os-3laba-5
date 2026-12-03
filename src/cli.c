#include "cli.h"

#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *skip_spaces(const char *text) {
    while (isspace((unsigned char)*text)) {
        ++text;
    }
    return text;
}

static bool read_int(const char **cursor, int *value) {
    const char *start = skip_spaces(*cursor);
    char *end;
    errno = 0;
    long number = strtol(start, &end, 10);

    if (start == end || errno == ERANGE || number < INT_MIN || number > INT_MAX ||
        (*end != '\0' && !isspace((unsigned char)*end))) {
        return false;
    }

    *cursor = end;
    *value = (int) number;
    return true;
}

static bool read_size(const char **cursor, size_t *value) {
    const char *start = skip_spaces(*cursor);
    if (*start == '-') {
        return false;
    }

    char *end;
    errno = 0;
    uintmax_t number = strtoumax(start, &end, 10);
    if (start == end || errno == ERANGE || number > SIZE_MAX ||
        (*end != '\0' && !isspace((unsigned char)*end))) {
        return false;
    }

    *cursor = end;
    *value = number;
    return true;
}

static bool at_end(const char *cursor) {
    return *skip_spaces(cursor) == '\0';
}

static void run_prime_count(const struct Contract *contract, const char *cursor) {
    int a;
    int b;
    if (!read_int(&cursor, &a) || !read_int(&cursor, &b) || !at_end(cursor)) {
        fprintf(stderr, "Usage: 1 A B\n");
        return;
    }

    int count = contract->prime_count(a, b);
    if (count < 0) {
        perror("PrimeCount");
        return;
    }

    printf("%d\n", count);
}

static void run_sort(const struct Contract *contract, const char *cursor) {
    size_t size;
    if (!read_size(&cursor, &size) || size > strlen(cursor) || size > SIZE_MAX / sizeof(int)) {
        fprintf(stderr, "Usage: 2 N value1 ... valueN\n");
        return;
    }

    int *array = NULL;
    if (size != 0) {
        array = malloc(size * sizeof(*array));
        if (array == NULL) {
            perror("malloc");
            return;
        }
    }

    size_t i = 0;
    while (i < size && read_int(&cursor, &array[i])) {
        ++i;
    }

    if (i != size || !at_end(cursor)) {
        fprintf(stderr, "Usage: 2 N value1 ... valueN\n");
        free(array);
        return;
    }

    int *sorted = contract->sort(array, size);
    if (sorted == NULL && size != 0) {
        perror("Sort");
    } else {
        for (size_t index = 0; index < size; ++index) {
            printf("%s%d", index == 0 ? "" : " ", sorted[index]);
        }
        putchar('\n');
    }

    free(array);
}

enum CliResult run_cli(const struct Contract *contract, bool can_switch) {
    char *line = NULL;
    size_t capacity = 0;
    enum CliResult result = CLI_EOF;

    for (;;) {
        ssize_t length = getline(&line, &capacity, stdin);
        if (length == -1) {
            if (ferror(stdin) || !feof(stdin)) {
                perror("getline");
                result = CLI_ERROR;
            }
            break;
        }

        if (memchr(line, '\0', (size_t) length) != NULL) {
            fprintf(stderr, "Invalid command\n");
            continue;
        }

        const char *cursor = line;
        if (at_end(cursor)) {
            continue;
        }

        int command;
        if (!read_int(&cursor, &command)) {
            fprintf(stderr, "Invalid command\n");
            continue;
        }

        switch (command) {
            case 0:
                if (!at_end(cursor)) {
                    fprintf(stderr, "Usage: 0\n");
                } else if (!can_switch) {
                    fprintf(stderr, "Switching is not supported\n");
                } else {
                    result = CLI_SWITCH;
                }
                break;
            case 1:
                run_prime_count(contract, cursor);
                break;
            case 2:
                run_sort(contract, cursor);
                break;
            default:
                fprintf(stderr, "Unknown command: %d\n", command);
                break;
        }

        if (fflush(stdout) == EOF || ferror(stdout)) {
            perror("fflush");
            result = CLI_ERROR;
        }
        if (result != CLI_EOF) {
            break;
        }
    }

    free(line);
    return result;
}
