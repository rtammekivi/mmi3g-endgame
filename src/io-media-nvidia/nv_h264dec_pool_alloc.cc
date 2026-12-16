/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned int);
void *hc_alloc(unsigned n) __asm__("FUN_0816fee0");
void hc_free(void *p) __asm__("FUN_0816ff20");

struct hc_Q {
    int d[12];
    int get(unsigned char *v, int timeout) __asm__("FUN_0824d860");
};

struct hc_Q2 {
    int d[12];
    int get(unsigned char *v, int timeout) __asm__("FUN_0824d5e0");
};

struct hc_Buf {
    unsigned size;
    unsigned char *base;
    int ref1;
    int ref2;
    void release()
    {
        if (base)
            hc_free(base);
        base = 0;
    }
};

struct hc_Pool {
    void *vt;
    hc_Buf b0[20];
    hc_Buf b1[20];
    hc_Buf b2[10];
    hc_Q q0;
    int last0;
    hc_Q q1;
    int last1;
    hc_Q2 q2;
    int last2;

    int alloc(int type, unsigned flags, unsigned size, unsigned char **out) __asm__("FUN_0824c7c0");
};

int hc_Pool::alloc(int type, unsigned flags, unsigned size, unsigned char **out)
{
    unsigned char c = 0;
    if (type == 0) {
        if (last0 == -1) {
            q0.get(&c, -1);
            if (b0[c].size != size) {
                b0[c].release();
                b0[c].size = size;
                b0[c].base = (unsigned char *)hc_alloc(size * 10);
                if (!b0[c].base)
                    return 0x8000000a;
            }
            memset(b0[c].base, 0, size * 10);
            if (flags & 1) {
                b0[c].ref1++;
                b0[c].ref2++;
                last0 = c;
                *out = b0[c].base;
            } else if (flags & 2) {
                b0[c].ref1++;
                b0[c].ref2++;
                last0 = c;
                { unsigned char *p = b0[c].base; *out = p + (b0[c].size >> 1) * 10; }
            } else {
                b0[c].ref1++;
                *out = b0[c].base;
            }
        } else {
                if (flags & 1)
                    *out = b0[last0].base;
                else
                    { unsigned char *p = b0[last0].base; *out = p + (b0[last0].size >> 1) * 10; }
            last0 = -1;
            return 0;
        }
    } else if (type == 1) {
        if (last1 == -1) {
            q1.get(&c, -1);
            if (b1[c].size != size) {
                b1[c].release();
                b1[c].size = size;
                b1[c].base = (unsigned char *)hc_alloc(size * 0x1c4);
                if (!b1[c].base)
                    return 0x8000000a;
            }
            if (flags & 1) {
                b1[c].ref1++;
                b1[c].ref2++;
                last1 = c;
                *out = b1[c].base;
            } else if (flags & 2) {
                b1[c].ref1++;
                b1[c].ref2++;
                last1 = c;
                { unsigned char *p = b1[c].base; *out = p + (b1[c].size >> 1) * 0x1c4; }
            } else {
                b1[c].ref1++;
                *out = b1[c].base;
            }
        } else {
                if (flags & 1)
                    *out = b1[last1].base;
                else
                    { unsigned char *p = b1[last1].base; *out = p + (b1[last1].size >> 1) * 0x1c4; }
            last1 = -1;
            return 0;
        }
    } else if (type == 2) {
        if (last2 == -1) {
            q2.get(&c, -1);
            if (b2[c].size != size) {
                b2[c].release();
                b2[c].size = size;
                b2[c].base = (unsigned char *)hc_alloc(size * 0xf64);
                if (!b2[c].base)
                    return 0x8000000a;
            }
            if (flags & 1) {
                b2[c].ref1++;
                b2[c].ref2++;
                last2 = c;
                *out = b2[c].base;
            } else if (flags & 2) {
                b2[c].ref1++;
                b2[c].ref2++;
                last2 = c;
                { unsigned char *p = b2[c].base; *out = p + (b2[c].size >> 1) * 0xf64; }
            } else {
                b2[c].ref1++;
                *out = b2[c].base;
            }
        } else {
                if (flags & 1)
                    *out = b2[last2].base;
                else
                    { unsigned char *p = b2[last2].base; *out = p + (b2[last2].size >> 1) * 0xf64; }
            last2 = -1;
            return 0;
        }
    }
    return 0;
}
