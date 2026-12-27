/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include "tokenizer.h"

void tokInit(CTokenizer *t, const char *buf, int mode) __asm__("FUN_08081550");
unsigned long tokReadHex(CTokenizer *t) __asm__("FUN_080810a4");

const char *sensorsVersion(void) __asm__("FUN_0808056c");
const char *sensorsVersion(void)
{
    return "\n!14!ndr\\src\\NavLibs\\Sensors\\private\\version.cpp!NAVLIBS_SENSORS 4.2.0!2007-12-12!41!\n";
}

unsigned char nmeaChecksum(const char *s, int type, int ver) __asm__("FUN_08080580");
unsigned char nmeaChecksum(const char *s, int type, int ver)
{
    unsigned char cs = 0;
    char c;
    if (ver == 0 || ver > 399 || type == 4) {
        short i = 0;
        int all = (ver > 9999 || type == 4) == 0;
        while ((c = *s) != 0) {
            unsigned char u = c;
            s++;
            if (i > 0)
                cs ^= u;
            else if (all)
                cs ^= u;
            i++;
        }
    } else if (ver >= 200 && ver <= 399) {
        while ((c = *s) != 0) {
            s++;
            cs += c;
        }
    }
    return cs;
}

int nmeaChecksumOk(const char *p) __asm__("FUN_0808060c");
int nmeaChecksumOk(const char *p)
{
    unsigned char sum = 0x24, x1 = 0x24;
    int ok = 1;
    unsigned char x2 = 0;
    CTokenizer t;
    while (*p != 0 && *p != '*') {
        sum += *p;
        x1 ^= *p;
        x2 ^= *p;
        p++;
    }
    if (*p == '*') {
        unsigned char v;
        tokInit(&t, p + 1, 0);
        v = tokReadHex(&t);
        if (v != sum && v != x2 && v != x1)
            ok = 0;
    }
    return ok;
}
