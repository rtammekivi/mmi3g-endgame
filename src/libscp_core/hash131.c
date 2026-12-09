#include "scp.h"

unsigned int sHash_Text(const char *text) __asm__("FUN_0000be80");

unsigned int sHash_Text(const char *text)
{
    unsigned int h = 0;

    while (*text != 0) {
        h = h * 131 + (unsigned char)*text++;
    }
    return h;
}
