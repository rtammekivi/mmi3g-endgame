#include "mmeint.h"

int mme_trim_line(char *line)
{
    char *p;
    int len = 0;

    if (line) {
        len = strlen(line);
        for (p = line + len - 1; p >= line; p--) {
            switch (*p) {
            case '\t':
            case '\n':
            case '\r':
            case ' ':
                *p = 0;
                len--;
                break;
            default:
                p = line;
                break;
            }
        }
    }
    return len;
}
