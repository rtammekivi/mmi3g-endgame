/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
void *hx_memset(void *d, int c, unsigned n) __asm__("memset");

union hd_pe {
    struct {
        unsigned char idx : 7;
        unsigned char flag : 1;
    };
    unsigned char b;
} __attribute__((packed));

struct hd_poc {
    unsigned short top;
    unsigned short bot;
    unsigned short f0;
    unsigned short f1;
    unsigned short f2;
    unsigned short f3;
} __attribute__((packed));

struct hd_sp {
    char pad0[10];
    unsigned short id;
    unsigned short cnt;
    char pad14[2];
    unsigned char type;
    unsigned char b17;
    unsigned char b18;
    unsigned char b19;
    unsigned char b20;
    unsigned char b21;
    unsigned char b22;
    char pad23;
    hd_pe ref[2][32];
    hd_poc poc[2][32];
    unsigned char b358;
    unsigned char b359;
    unsigned char b35a;
    unsigned char b35b;
    unsigned char b35c;
    unsigned char b35d;
    char pad35e[2];
} __attribute__((packed));

static inline void put16(unsigned char *d, unsigned short v)
{
    d[0] = v;
    d[1] = v >> 8;
}

struct hd_ref {
    int id;
    int flag;
};

struct hd_fr {
    int a;
    int b;
};

struct hd_pic {
    int id;
    int type;
    char pad8[48 - 8];
    int f48, f52, f56, f60, f64, f68, f72, f76, f80, f84, f88, f92;
    char pad96[0x36c - 96];
    int f36c, f370;
    char pad374[0x37c - 0x374];
    int top[2][32];
    int bot[2][32];
    char pad57c[0x584 - 0x57c];
    hd_fr fa[2][32];
    hd_fr fb[2][32];
};

class hd_dxva2 {
public:
    virtual int v0();
    int f4, f8, f12, f16, f20, f24, f28;
    short cbf[3];
    int f40, f44, f48, f52;

    void slice(hd_sp *o, hd_pic *p, hd_ref *l0, hd_ref *l1) __asm__("FUN_0824e820");
};

void hd_dxva2::slice(hd_sp *o, hd_pic *p, hd_ref *l0, hd_ref *l1)
{

    hx_memset(o, 0, sizeof *o);
    if (p->id == f24) {
        o--;
        o->cnt++;
        return;
    }
    f52 += sizeof *o;
    f24 = p->id;
    o->id = p->id;
    o->cnt = 1;
    o->type = p->type;
    o->b17 = p->f36c;
    o->b18 = p->f370;
    o->b19 = p->f60;
    o->b20 = p->f64;
    o->b21 = p->f88;
    o->b22 = p->f92;
    o->b358 = p->f80;
    o->b359 = p->f72;
    o->b35a = p->f48;
    o->b35b = p->f52;
    o->b35c = p->f68;
    o->b35d = p->f84;
    if (o->type == 2 || o->type == 4) {
        for (int i = 0; i < 32; i++) {
            o->ref[0][i].b = 0xff;
            o->ref[1][i].b = 0xff;
        }
    } else if (o->type == 0 || o->type == 3) {
        for (int i = 0; i < 32; i++) {
            if (l0[i].id == -1) {
                o->ref[0][i].b = 0xff;
            } else {
                o->ref[0][i].idx = l0[i].id;
                o->ref[0][i].flag = l0[i].flag;
            }
        }
    } else {
        for (int i = 0; i < 32; i++) {
            if (l0[i].id == -1) {
                o->ref[0][i].b = 0xff;
            } else {
                o->ref[0][i].idx = l0[i].id;
                o->ref[0][i].flag = l0[i].flag;
            }
            if (l1[i].id == -1) {
                o->ref[1][i].b = 0xff;
            } else {
                o->ref[1][i].idx = l1[i].id;
                o->ref[1][i].flag = l1[i].flag;
            }
        }
    }
    if (!f28)
        return;
    for (int i = 0; i < 32; i++) {
        if (o->ref[0][i].b != 0xff) {
            o->poc[0][i].top = p->top[0][i];
            put16((unsigned char *)&o->poc[0][i].bot, p->bot[0][i]);
            put16((unsigned char *)&o->poc[0][i].f0, p->fa[0][i].a);
            put16((unsigned char *)&o->poc[0][i].f1, p->fb[0][i].a);
            put16((unsigned char *)&o->poc[0][i].f2, p->fa[0][i].b);
            put16((unsigned char *)&o->poc[0][i].f3, p->fb[0][i].b);
        }
        if (o->ref[1][i].b != 0xff) {
            put16((unsigned char *)&o->poc[1][i].top, p->top[1][i]);
            put16((unsigned char *)&o->poc[1][i].bot, p->bot[1][i]);
            put16((unsigned char *)&o->poc[1][i].f0, p->fa[1][i].a);
            put16((unsigned char *)&o->poc[1][i].f1, p->fb[1][i].a);
            put16((unsigned char *)&o->poc[1][i].f2, p->fa[1][i].b);
            put16((unsigned char *)&o->poc[1][i].f3, p->fb[1][i].b);
        }
    }
}
