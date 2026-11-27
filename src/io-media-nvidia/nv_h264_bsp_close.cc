/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 _ZdaPv=0x08045984 */
struct gb_bits {
    unsigned char *data;
    int x4;
    unsigned int pos;
};

struct gb_sps {
    char pad0[0x154];
    int w1;
    int h1;
};

struct gb_dev;
struct gb_dev_vt {
    void *v0;
    int (*alloc)(gb_dev *d, int n);
    void *v2;
    void (*attach)(gb_dev *d, gb_bits *b);
    void *v4;
    void (*release)(gb_dev *d);
};
struct gb_dev {
    gb_dev_vt *vt;
};

struct gb_sub {
    int x0;
    int x4;
    int x8;
    int x12;
    gb_dev *dev;
    char pad20[0x294 - 20];
    void *pps2[32];
    char pad314[0x318 - 0x314];
    int arg;
    long long t0;
    long long t1;
    int t2;
    void *out;
    char pad334[0xbe0 - 0x334];
    void *pps[256];
    char padfe0[0xfe4 - 0xfe0];
    gb_sps *sps[32];
    int x1064;
    int x1068;
    char pad106c[0x1c88 - 0x106c];
    int x1c88;
    char pad1c8c[0x1c94 - 0x1c8c];
    int x1c94;
    int x1c98;
    char pad1c9c[0x1dd4 - 0x1c9c];
    long long ts[6];
    char pad1e04[0x1e24 - 0x1e04];
};

struct gb_bsp {
    void *vt;
    gb_bits bits;
    gb_sub c;
};

void gb_bsp_close(gb_bsp *p) __asm__("FUN_081db9e0");
void gb_bsp_reset(gb_bsp *p) __asm__("FUN_081dbae0");

void gb_bsp_close(gb_bsp *p)
{
    gb_sub *c = &p->c;
    int i;
    for (i = 0; i < 32; i++) {
        if (c->sps[i]) {
            delete c->sps[i];
            c->sps[i] = 0;
        }
        if (c->pps2[i]) {
            delete (char *)c->pps2[i];
            c->pps2[i] = 0;
        }
    }
    for (i = 0; i < 256; i++) {
        if (c->pps[i]) {
            delete (char *)c->pps[i];
            c->pps[i] = 0;
        }
    }
    if (p->bits.data)
        delete[] p->bits.data;
    p->bits.data = 0;
}

void gb_bsp_reset(gb_bsp *p)
{
    gb_sub *c = &p->c;
    p->c.x0 = 0;
    c->x4 = 0;
    c->x8 = 0;
}
