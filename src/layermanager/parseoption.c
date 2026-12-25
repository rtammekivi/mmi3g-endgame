#include <stddef.h>
#include <string.h>
#include "options.h"

int parseOption(char *line, char *const *names, char **value)
{
    char *const *entry = NULL;
    char *name;
    char *text;
    int found = -1;
    int i;
    int bad = 0;

    if (line == NULL)
        return -1;
    if (names == NULL)
        return -1;
    if (*names == NULL)
        return -1;
    if (value == NULL)
        return -1;
    *value = NULL;
    while (*line != '\0' && (*line == ' ' || *line == '\t'))
        line++;
    if (*line == '\0')
        bad = 1;
    if (bad)
        return -1;
    if (*line == '=')
        bad = 1;
    if (bad)
        return -1;
    name = line;
    while (*line != '\0' && *line != '=' && *line != ' ' && *line != '\t')
        line++;
    if (*line == '=') {
        *line++ = '\0';
    } else {
        if (*line == '\0')
            return -1;
        *line++ = '\0';
        if (*line != '=')
            return -1;
        line++;
    }
    while (*line != '\0' && (*line == ' ' || *line == '\t'))
        line++;
    if (*line == '\0')
        return -1;
    text = line;
    while (*line != '\0')
        line++;
    while (*line == '\0' || *line == ' ' || *line == '\t' || *line == '\n' || *line == '\r')
        line--;
    line++;
    *line = '\0';
    for (i = 0, entry = names; *entry != NULL; entry++, i++) {
        if (strcmp(*entry, name) == 0) {
            found = i;
            *value = text;
            break;
        }
    }
    return found;
}
