/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc _ZdlPv=0x08045420 _ZdaPv=0x08045984 */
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

struct gb_tm {
    long long a;
    long long b;
    int c;
};

struct gb_ts {
    long long v[6];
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
    gb_tm tm;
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
    gb_ts ts;
    char pad1e04[0x1e24 - 0x1e04];
};

struct gb_bsp {
    void *vt;
    gb_bits bits;
    gb_sub c;
};

void gb_bsp_parse(gb_bsp *p) __asm__("FUN_081db860");
int gb_bsp_init(gb_bsp *p, int arg) __asm__("FUN_081db920");
void gb_bsp_close(gb_bsp *p) __asm__("FUN_081db9e0");
int gb_expect(gb_bits *b, unsigned char n, unsigned int v) __asm__("FUN_081db000");
int gb_aligned(gb_bits *b) __asm__("FUN_081db240");
void gb_bsp_flush(gb_bsp *p, int x) __asm__("FUN_081ddb00");
int gb_bsp_next(gb_bsp *p) __asm__("FUN_081dddc0");
void *gb_bsp_out(int arg) __asm__("FUN_081dde40");
gb_dev *gb_dev_create(void) __asm__("FUN_08258440");

int gb_bsp_init(gb_bsp *p, int arg)
{
    gb_sub *c = &p->c;
    c->arg = arg;
    c->out = gb_bsp_out(arg);
    gb_bits *b = &p->bits;
    c->x1064 = 0;
    c->x1c88 = -1;
    c->x1c94 = -1;
    p->c.x0 = 0;
    c->x12 = 0;
    c->x1c98 = 0;
    gb_tm *t = &p->c.tm;
    t->a = 0;
    t->b = 0;
    t->c = 0;
    c->x1068 = 0;
    p->bits.data = new unsigned char[0x10000];
    gb_ts *ts = &p->c.ts;
    ts->v[0] = 0;
    ts->v[1] = 0;
    ts->v[2] = 0;
    ts->v[3] = 0;
    ts->v[4] = 0;
    ts->v[5] = 0;
    gb_dev *d = gb_dev_create();
    gb_dev_vt *v = d->vt;
    c->dev = d;
    v->attach(d, b);
    c->x4 = 0;
    c->x8 = 0;
    return 1;
}
