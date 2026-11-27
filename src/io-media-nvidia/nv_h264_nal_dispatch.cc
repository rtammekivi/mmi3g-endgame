/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fz_bits {
    unsigned char *buf;
    int len;
    int pos;
};

struct fz_nal {
    int ref_idc;
    int type;
};

struct fz_dsub {
    int x0[3];
    fz_nal store;
    fz_nal *nal;
};

struct fz_dctx {
    char pad0[16];
    int total;
    char pad1[0x4eec - 20];
    int x4eec;
    char pad2[0x4f04 - 0x4eec - 4];
    int x4f04;
    char pad4[0x6c7c - 0x4f04 - 4];
    fz_dsub sub;
};

struct fz_dparser {
    char pad0[68];
    fz_dctx ctx;
    char pad2[0x7e0c - 68 - sizeof(fz_dctx)];
    fz_bits bits;
};

int fz_expect(fz_bits *b, unsigned char n, unsigned int v) __asm__("FUN_081db000");
unsigned int fz_u2(fz_bits *b) __asm__("FUN_081dade0");
unsigned int fz_u5(fz_bits *b) __asm__("FUN_081daea0");

void fz_on_partition_a(fz_dparser *p) __asm__("FUN_081cf9a0");
void fz_on_partition_b(fz_dparser *p) __asm__("FUN_081cfa00");
void fz_on_partition_c(fz_dparser *p) __asm__("FUN_081cfa60");
void fz_on_sei(fz_dparser *p) __asm__("FUN_081cf820");
void fz_on_sps(fz_dparser *p) __asm__("FUN_081cf020");
void fz_on_pps(fz_dparser *p) __asm__("FUN_081cf4a0");
void fz_on_aud(fz_dparser *p) __asm__("FUN_081cf8a0");
void fz_on_eoseq(fz_dparser *p) __asm__("FUN_081cf8e0");
void fz_on_eostream(fz_dparser *p) __asm__("FUN_081cf900");
void fz_on_filler(fz_dparser *p) __asm__("FUN_081cf920");
void fz_slice_header(fz_dparser *p) __asm__("FUN_081cfbe0");
void fz_slice_data(fz_dparser *p) __asm__("FUN_081d0980");
void fz_slice_end(fz_dparser *p) __asm__("FUN_081cfac0");

void fz_emit(fz_dparser *p, int len, unsigned char *data) __asm__("FUN_081d4cc0");
static void fz_on_slice(fz_dparser *p);

void fz_emit(fz_dparser *p, int len, unsigned char *data)
{
    fz_dctx *c = &p->ctx;
    if (c->x4f04 || c->x4eec)
        return;
    c->total += len;
    fz_bits *b = &p->bits;
    b->buf = data;
    b->len = len;
    b->pos = 0;
    fz_dsub *s = &c->sub;
    s->nal = &p->ctx.sub.store;
    __builtin_memset(s->nal, 0, sizeof(fz_nal));
    fz_expect(b, 1, 0);
    s->nal->ref_idc = fz_u2(b);
    s->nal->type = fz_u5(b);
    switch (s->nal->type) {
    case 2:
        fz_on_partition_a(p);
        break;
    case 3:
        fz_on_partition_b(p);
        break;
    case 4:
        fz_on_partition_c(p);
        break;
    case 6:
        fz_on_sei(p);
        break;
    case 7:
        fz_on_sps(p);
        break;
    case 8:
        fz_on_pps(p);
        break;
    case 9:
        fz_on_aud(p);
        break;
    case 10:
        fz_on_eoseq(p);
        break;
    case 11:
        fz_on_eostream(p);
        break;
    case 12:
        fz_on_filler(p);
        break;
    case 1:
    case 5:
    case 19:
        fz_on_slice(p);
        break;
    }
}

static void fz_on_slice(fz_dparser *p)
{
    fz_slice_header(p);
    if (!p->ctx.x4eec) {
        fz_slice_data(p);
        fz_slice_end(p);
    }
}
