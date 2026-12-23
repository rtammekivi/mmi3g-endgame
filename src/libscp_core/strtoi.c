#include "scp.h"

int strtoi(const char *text, unsigned int len, int *value);

int strtoi(const char *text, unsigned int len, int *value)
{
    int last = '7';
    int sign = 1;
    int v = 0;
    int ret = 1;
    int ok = 1;
    unsigned int i;
    int check;

    if (text == NULL || value == NULL) {
        ret = 0;
    } else {
        *value = 0;
        if (*text == '-') {
            last = 40;
            len--;
            text++;
            sign = -1;
        }
        for (i = 0; i < len; i++) {
            if (*text < '0') {
                ret = 0;
            } else if (*text > '9') {
                ret = 0;
            } else if (v > 214748363 && *text > last) {
                v = 0x7fffffff;
                text++;
            } else {
                v = v * 10 + *text++ - '0';
            }
        }
        check = v;
        text--;
        i = len;
        while (i != 0 && *text >= '0' && *text <= '9' && ok == 1) {
            i--;
            if (check % 10 == *text - '0') {
                check /= 10;
                if (i != 0) {
                    text--;
                }
            } else {
                ok = 0;
            }
        }
        if (!ok) {
            if (sign > 0) {
                *value = 0x7fffffff;
            } else {
                *value = 0x80000000;
            }
        } else if (v == 0x7fffffff && sign == -1) {
            *value = 0x80000000;
        } else {
            *value = v * sign;
        }
    }
    return ret;
}
