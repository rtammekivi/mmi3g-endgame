/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__(".set _ZN4hc_Q3putERKhi, FUN_0824d1c0");
__asm__(".set _ZN5hc_Q23putERKhi, FUN_0824d520");

struct hc_Q {
    int d[12];
    int put(const unsigned char &v, int timeout);
};

struct hc_Q2 {
    int d[12];
    int put(const unsigned char &v, int timeout);
};

struct hc_Buf {
    unsigned size;
    char *base;
    int ref1;
    int ref2;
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
    int release(int type, void *addr) __asm__("FUN_0824ce60");
};
int hc_Pool::release(int type, void *addr)
{
    int i;
    if (type == 0) {
        for (i = 0; i < 20; i++) {
            if (addr == b0[i].base) {
                b0[i].ref1--;
                break;
            } else if (addr == b0[i].base + (b0[i].size >> 1) * 10) {
                b0[i].ref2--;
                break;
            }
        }
        if (i < 20 && b0[i].ref1 == 0 && b0[i].ref2 == 0)
            q0.put(i, -1);
    } else if (type == 1) {
        for (i = 0; i < 20; i++) {
            if (addr == b1[i].base) {
                b1[i].ref1--;
                break;
            } else if (addr == b1[i].base + (b1[i].size >> 1) * 0x1c4) {
                b1[i].ref2--;
                break;
            }
        }
        if (i < 20 && b1[i].ref1 == 0 && b1[i].ref2 == 0)
            q1.put(i, -1);
    } else if (type == 2) {
        for (i = 0; i < 10; i++) {
            if (addr == b2[i].base) {
                b2[i].ref1--;
                break;
            } else if (addr == b2[i].base + (b2[i].size >> 1) * 0xf64) {
                b2[i].ref2--;
                break;
            }
        }
        if (i < 10 && b2[i].ref1 == 0 && b2[i].ref2 == 0)
            q2.put(i, -1);
    }
    return 0;
}
