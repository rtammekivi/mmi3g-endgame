#include "scp.h"

unsigned int sHash_Name(const char *text) __asm__("FUN_000121fc");

unsigned int sHash_Name(const char *text)
{
    unsigned int h = 0;

    if (text != NULL) {
        while (*text != 0) {
            h = h * 131 + (unsigned char)*text++;
        }
    }
    return h;
}
