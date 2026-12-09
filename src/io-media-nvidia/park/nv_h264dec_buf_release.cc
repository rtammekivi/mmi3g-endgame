/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-cse-follow-jumps */
struct hc_BQueue {
    int d[13];
};

int hc_bqueue_put(hc_BQueue *q, const unsigned char *v, int timeout) __asm__("FUN_0824d1c0");
int hc_bqueue_put2(hc_BQueue *q, const unsigned char *v, int timeout) __asm__("FUN_0824d520");

struct hc_Buf {
    unsigned size;
    unsigned base;
    int ref1;
    int ref2;
};

struct hc_Pool {
    void *vt;
    hc_Buf b0[20];
    hc_Buf b1[20];
    hc_Buf b2[10];
    hc_BQueue q0;
    hc_BQueue q1;
    hc_BQueue q2;
};

int hc_pool_release(hc_Pool *p, int type, unsigned addr) __asm__("FUN_0824ce60");
int hc_pool_release(hc_Pool *p, int type, unsigned addr)
{
    int i;

    if (type == 0) {
        for (i = 0; i < 20; i++) {
            if (p->b0[i].base == addr) {
                p->b0[i].ref1--;
                break;
            }
            if (p->b0[i].base + (p->b0[i].size >> 1) * 10 == addr) {
                p->b0[i].ref2--;
                break;
            }
        }
        if (i < 20 && p->b0[i].ref1 == 0 && p->b0[i].ref2 == 0) {
            unsigned char c = i;
            hc_bqueue_put(&p->q0, &c, -1);
        }
    } else if (type == 1) {
        for (i = 0; i < 20; i++) {
            if (p->b1[i].base == addr) {
                p->b1[i].ref1--;
                break;
            }
            if (__builtin_expect(!!(p->b1[i].base + (p->b1[i].size >> 1) * 0x1c4 == addr), 1)) {
                p->b1[i].ref2--;
                break;
            }
        }
        if (i < 20 && p->b1[i].ref1 == 0 && p->b1[i].ref2 == 0) {
            unsigned char c = i;
            hc_bqueue_put(&p->q1, &c, -1);
        }
    } else if (type == 2) {
        for (i = 0; i < 10; i++) {
            if (p->b2[i].base == addr) {
                p->b2[i].ref1--;
                break;
            }
            if (__builtin_expect(p->b2[i].base + (p->b2[i].size >> 1) * 0xf64 == addr, 1)) {
                p->b2[i].ref2--;
                break;
            }
        }
        if (i < 10 && p->b2[i].ref1 == 0 && p->b2[i].ref2 == 0) {
            unsigned char c = i;
            hc_bqueue_put2(&p->q2, &c, -1);
        }
    }
    return 0;
}
