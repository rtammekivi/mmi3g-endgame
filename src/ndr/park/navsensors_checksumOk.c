#include "../tokenizer.h"

void tokInit(CTokenizer *t, const char *buf, int mode) __asm__("FUN_08081550");
unsigned long tokReadHex(CTokenizer *t) __asm__("FUN_080810a4");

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

static __inline__ void ubxChecksum(const unsigned char *data, short len, unsigned char *a, unsigned char *b)
{
    int i;
    for (i = 0; i < len; i++) {
        *a += data[i];
        *b += *a;
    }
}

typedef struct UbxFrame {
    short time;
    unsigned char cls;
    unsigned char id;
    unsigned short len;
    unsigned char ckA;
    unsigned char ckB;
    unsigned char payload[256];
} UbxFrame;

int ubxFrameOk(const UbxFrame *f) __asm__("FUN_080806c0");
int ubxFrameOk(const UbxFrame *f)
{
    unsigned char lo, hi;
    unsigned char a, b;

    if (f->len > 256)
        return 0;
    lo = f->len;
    hi = f->len >> 8;
    a = 0;
    b = 0;
    ubxChecksum(&f->cls, 1, &a, &b);
    ubxChecksum(&f->id, 1, &a, &b);
    ubxChecksum(&lo, 1, &a, &b);
    ubxChecksum(&hi, 1, &a, &b);
    ubxChecksum(f->payload, f->len, &a, &b);
    return a == f->ckA && b == f->ckB;
}
