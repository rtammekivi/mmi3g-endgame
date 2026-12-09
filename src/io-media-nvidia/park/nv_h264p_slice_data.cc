/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fs_bits {
    unsigned char *buf;
    unsigned int len;
    unsigned int pos;
};

struct fs_pps {
    int x0;
    int x4;
    int cabac;
    char pad12[152 - 12];
    int qp;
};

struct fs_slice {
    int first_mb;
    int x4;
    int type;
    char pad12[64 - 12];
    int x64;
    int x68;
    int qp_delta;
};

struct fs_sh {
    int field;
    int qp;
    int mb;
};

struct fs_cnt {
    int x0;
    int n;
};

struct fs_ctx {
    char pad0[0x4efc];
    fs_cnt cnt;
    char pad4f04[0x6c70 - 0x4f04];
    int mbaff;
    char pad6c74[0x6c7c - 0x6c74];
    fs_sh sh;
    char pad6c88[0x7118 - 0x6c88];
    fs_pps *pps;
    char pad711c[0x7d38 - 0x711c];
    fs_slice *slice;
};

struct fs_parser {
    char pad0[68];
    fs_ctx ctx;
    char pad[0x7e0c - 68 - sizeof(fs_ctx)];
    fs_bits bits;
};

int fs_aligned(fs_bits *b) __asm__("FUN_081db240");
int fs_expect(fs_bits *b, unsigned char n, unsigned int v) __asm__("FUN_081db000");
int fs_u1(fs_bits *b) __asm__("FUN_081dada0");
int fs_ue(fs_bits *b) __asm__("FUN_081db060");
void fs_cabac_init(fs_parser *p, int first, int type, int qp, int idc) __asm__("FUN_081d7780");
void fs_cavlc_init(fs_parser *p, int first) __asm__("FUN_081d5a00");
int fs_ev_slice(fs_parser *p, const fs_slice *slice) __asm__("FUN_081d40a0");
int fs_ev_pair(fs_parser *p, int a, int b) __asm__("FUN_081d4100");
int fs_mb_nbrs(fs_parser *p) __asm__("FUN_081d0e40");
int fs_cabac_mb(fs_parser *p, int mb) __asm__("FUN_081d7840");
void fs_mb_init(fs_parser *p) __asm__("FUN_081d1b80");
int fs_next_mb(fs_parser *p, int mb) __asm__("FUN_081d3340");
int fs_more_rbsp(fs_parser *p) __asm__("FUN_081d3360");
int fs_field_flag(fs_parser *p) __asm__("FUN_081d7c80");
int fs_skip_flag(fs_parser *p) __asm__("FUN_081d7c00");
int fs_end_of_slice(fs_parser *p) __asm__("FUN_081d7d40");
void fs_mb_start(fs_parser *p) __asm__("FUN_081d1280");

void fs_slice_data(fs_parser *p) __asm__("FUN_081d0980");
void fs_slice_data(fs_parser *p)
{
    fs_ctx *c = &p->ctx;
    int skip, prev, pend, start, more;
    skip = 0;
    c->sh.field = 0;
    int qp = c->pps->qp + c->slice->qp_delta + 26;
    c->sh.qp = qp;
    if (!(c->pps->cabac)) { fs_cavlc_init(p, c->slice->first_mb); } else {
        for (;;) {
            if (fs_aligned(&p->bits))
                { break; }
            fs_expect(&p->bits, 1, 1);
        }
        fs_cabac_init(p, c->slice->first_mb, c->slice->type, qp, c->slice->x68);
    }
    fs_ev_slice(p, c->slice);
    start = c->cnt.n;
    c->sh.mb = c->slice->first_mb * (1 + c->mbaff);
    more = 1;
    prev = 0;
    pend = 0;
    do {
        if ((unsigned)(c->cnt.n - start) > 99) {
            { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
            fs_ev_pair(p, start, c->cnt.n);
            start = c->cnt.n;
        }
        if (c->pps->cabac) {
            { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
            fs_mb_nbrs(p);
            fs_cabac_mb(p, c->sh.mb);
        }
        if (c->slice->type != 2 && c->slice->type != 4) {
            if (!c->pps->cabac) {
                int run = fs_ue(&p->bits);
                prev = run > 0;
                for (int i = 0; i < run; i++) {
                    if (c->mbaff && c->sh.mb % 2 == 1 && pend) {
                        c->sh.mb--;
                        c->sh.field = -1;
                        fs_mb_init(p);
                        c->sh.mb++;
                        pend = 0;
                        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
                    }
                    if (c->mbaff && (c->sh.mb & 1) == 0)
                        { pend = 1; }
                    else
                        { fs_mb_init(p); }
                    c->sh.mb = fs_next_mb(p, c->sh.mb);
                }
                more = fs_more_rbsp(p);
            } else {
                skip = fs_skip_flag(p);
                if (skip) {
                    if (c->mbaff && c->sh.mb % 2 == 1 && pend) {
                        c->sh.mb--;
                        c->sh.field = -1;
                        fs_mb_init(p);
                        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
                        c->sh.mb++;
                        pend = 0;
                    }
                    if (c->mbaff && (c->sh.mb & 1) == 0)
                        { pend = 1; }
                    else
                        { fs_mb_init(p); }
                }
                more = !skip;
            }
        }
        if (more) {
            if (c->mbaff && ((c->sh.mb & 1) == 0 || (c->sh.mb % 2 == 1 && prev))) {
                c->sh.field = c->pps->cabac ? fs_field_flag(p) : fs_u1(&p->bits);
                if (c->sh.mb % 2 == 1 && pend) {
                    c->sh.mb--;
                    fs_mb_init(p);
                    c->sh.mb++;
                    pend = 0;
                }
            }
            fs_mb_start(p);
        }
        if (!c->pps->cabac)
            { more = fs_more_rbsp(p); }
        else {
            if (c->slice->type != 2 && c->slice->type != 4)
                { prev = skip; }
            if (c->mbaff && (c->sh.mb & 1) == 0)
                { more = 1; }
            else
                { more = !fs_end_of_slice(p); }
        }
        c->sh.mb = fs_next_mb(p, c->sh.mb);
    } while (more);
    fs_ev_pair(p, start, c->cnt.n);
}
