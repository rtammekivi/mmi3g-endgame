typedef struct AnsEnc {
    char *f0;
    char *f4;
    char *f8;
    unsigned int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int *f48;
    int *f52;
    int *f56;
    short *f60;
    unsigned int *f64;
    int f68;
} AnsEnc;

extern int ans_put_word(AnsEnc *e, void *a, void *b, unsigned int w) __asm__("FUN_000352f8");

int ans_put_bits(AnsEnc *e, void *a, void *b, unsigned int v, int bits) __asm__("FUN_00035390");
int ans_put_bits(AnsEnc *e, void *a, void *b, unsigned int v, int bits)
{
    int rc = 0;
    unsigned int x;
    int q;
    int n;
    int pos;
    int i;

    if (e == 0)
        rc = 1;
    else if (a == 0)
        rc = 1;
    else if (b == 0)
        rc = 1;
    else if (bits > 32)
        rc = 1;
    else {
        x = 1 << bits;
        x |= v & e->f64[bits];
        n = bits + 1;
        q = v >> bits;
        pos = e->f16 + q;
        if (pos > 31) {
            for (i = 0; i < (int)((unsigned int)(e->f16 + q) >> 5); i++) {
                if (ans_put_word(e, a, b, e->f12) != 0)
                    rc = 3;
                e->f12 = 0;
            }
            pos = e->f16 + q;
            pos %= 32;
        }
        e->f16 = pos;
        while (n != 0) {
            pos = e->f16 + n;
            if (pos > 31) {
                e->f12 |= x >> (pos - 32);
                if (ans_put_word(e, a, b, e->f12) != 0)
                    rc = 3;
                e->f12 = 0;
                n -= 32 - e->f16;
                e->f16 = 0;
            } else {
                e->f16 = pos;
                e->f12 |= x << (32 - pos);
                n = 0;
            }
        }
    }
    return rc;
}
