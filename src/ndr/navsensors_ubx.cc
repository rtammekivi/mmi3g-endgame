/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */

typedef struct UbxFrame {
    short time;
    unsigned char cls;
    unsigned char id;
    unsigned short len;
    unsigned char ckA;
    unsigned char ckB;
    unsigned char payload[256];
} UbxFrame;

static inline void ubxChecksum(short len, unsigned char *a, unsigned char *b, const unsigned char *data)
{
    for (int i = 0; i < len; i++) {
        *a += data[i];
        *b += *a;
    }
}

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
    ubxChecksum(1, &a, &b, &f->cls);
    ubxChecksum(1, &a, &b, &f->id);
    ubxChecksum(1, &a, &b, &lo);
    ubxChecksum(1, &a, &b, &hi);
    ubxChecksum(f->len, &a, &b, f->payload);
    return a == f->ckA && b == f->ckB;
}
