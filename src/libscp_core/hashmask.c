#include "scp.h"

extern int hashMask __asm__("d_0005a368") __attribute__((visibility("hidden")));
extern int hashShift __asm__("d_0005a36c") __attribute__((visibility("hidden")));

unsigned int sHash_Mask(const char *text) __asm__("FUN_000174d4");

unsigned int sHash_Mask(const char *text)
{
    unsigned int h = 0;

    if (text != NULL) {
        if (hashMask == 0) {
            hashShift = 27;
            hashMask = -32;
        }
        while (*text != 0) {
            h = ((h & hashMask) ^ (h << hashShift)) ^ (unsigned char)*text++;
        }
    }
    return h;
}
