#include "scp.h"

static char numerals[] = "0123456789";

int itostr(int value, char **out);

int itostr(int value, char **out)
{
    int len = 0;
    int v;
    char *p;

    if (out == NULL || *out != NULL) {
        return 0;
    }
    if (value < 0) {
        len = 1;
    }
    v = value;
    do {
        len++;
        v /= 10;
    } while (v != 0);
    *out = internStarRec_PAL_calloc(len + 1, 1);
    if (*out == NULL) {
        return 0;
    }
    p = *out + len - 1;
    v = value;
    do {
        if (v < 0) {
            *p = numerals[-(v % 10)];
        } else {
            *p = *(v % 10 + numerals);
        }
        p--;
        v /= 10;
    } while (v != 0);
    if (value < 0) {
        *p = '-';
    }
    (*out)[len] = v;
    return 1;
}
