/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int ident_get(void *ident, const char *name, unsigned int *value, int *size);
int Srec_GetMelParams(void *ident, int *rate, int *high, int *order, int *flag4, int *flag0,
                      int *flag8) __asm__("FUN_080c0068");

extern char s_0816148c[];

int Srec_GetMelParams(void *ident, int *rate, int *high, int *order, int *flag4, int *flag0, int *flag8)
{
    int error;
    int size;
    unsigned int value;
    char code;
    unsigned int bits;

    *rate = 0;
    error = ident_get(ident, s_0816148c, &value, &size);
    if (error) {
        *flag4 = 0;
        *flag8 = 0;
        *flag0 = 0;
        *order = 18;
        return 0;
    }
    bits = value;
    code = (bits & 0xff000000) >> 24;
    *high = (bits & 0xff0000) >> 16;
    *order = ((bits & 0xf000) >> 12) + 10;
    *flag8 = (bits & 0x100) >> 8;
    *flag4 = (bits & 0x10) >> 4;
    *flag0 = bits & 1;
    switch (code) {
    case '0':
        *rate = 11025;
        break;
    case '1':
        *rate = 22050;
        break;
    case '2':
        *rate = 8000;
        break;
    case '3':
        *rate = 12000;
        break;
    case '4':
        *rate = 16000;
        break;
    default:
        error = 1;
        break;
    }
    return error;
}
