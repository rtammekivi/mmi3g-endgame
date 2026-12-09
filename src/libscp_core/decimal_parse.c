#include "scp.h"

int sDecimal_Parse(const char *text, unsigned int *out) __asm__("FUN_000392fc");

int sDecimal_Parse(const char *text, unsigned int *out)
{
    int ret = 0;
    int i = 0;
    unsigned int value = 0;

    if (out == NULL || text == NULL) {
        ret = 4;
    } else {
        while (text[i] != 0) {
            switch (text[i]) {
            case '0':
                value = value * 10;
                break;
            case '1':
                value = value * 10 + 1;
                break;
            case '2':
                value = value * 10 + 2;
                break;
            case '3':
                value = value * 10 + 3;
                break;
            case '4':
                value = value * 10 + 4;
                break;
            case '5':
                value = value * 10 + 5;
                break;
            case '6':
                value = value * 10 + 6;
                break;
            case '7':
                value = value * 10 + 7;
                break;
            case '8':
                value = value * 10 + 8;
                break;
            case '9':
                value = value * 10 + 9;
                break;
            default:
                ret = 4;
                break;
            }
            i++;
        }
        if (value > 99999999) {
            *out = 99999999;
        } else {
            *out = value;
        }
    }
    return ret;
}
