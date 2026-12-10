#include "scp.h"

unsigned int sHash_Name16(const char *text) __asm__("FUN_00023144");

unsigned int sHash_Name16(const char *text)
{
    unsigned short h = 0;

    if (text != NULL) {
        while (*text != 0) {
            h = h * 131 + (unsigned char)*text++;
        }
    }
    return h;
}
