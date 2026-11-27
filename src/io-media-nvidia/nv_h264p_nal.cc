/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_bits;

unsigned int fy_u16(fy_bits *b) __asm__("FUN_081dae20");
unsigned int fy_peek8(fy_bits *b) __asm__("FUN_081dabe0");
unsigned int fy_ue(fy_bits *b) __asm__("FUN_081db060");
int fy_expect(fy_bits *b, unsigned char n, unsigned int v) __asm__("FUN_081db000");
int fy_aligned(fy_bits *b) __asm__("FUN_081db240");

struct fy_sei {
    virtual void f0();
    virtual int next(int x);
};

struct fy_pps {
    int x0;
    int x4;
    int cabac;
    char pad[160];
    int redundant_pic_cnt_present;
};

struct fy_ctx {
    int x0;
    char pad0[0x7118 - 4];
    fy_pps *pps;
    char pad1[0x7dc4 - 0x7118 - 4];
    fy_sei *sei;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

struct fy_sei_msg {
    int w[0xc1c / 4];
};

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

void fy_sei_payload(fy_parser *p, fy_sei_msg *m) __asm__("FUN_081d0800");
int fy_more_rbsp(fy_parser *p) __asm__("FUN_081d3360");
void fy_slice_header(fy_parser *p) __asm__("FUN_081cfbe0");
void fy_slice_data(fy_parser *p) __asm__("FUN_081d0980");
int fy_more_rbsp_trailing(fy_parser *p) __asm__("FUN_081d3400");

void fy_trailing(fy_parser *p) __asm__("FUN_081cfb80");
void fy_slice_trailing(fy_parser *p) __asm__("FUN_081cfac0");
void fy_nal_sei(fy_parser *p) __asm__("FUN_081cf820");
void fy_nal_aud(fy_parser *p) __asm__("FUN_081cf8a0");
void fy_nal_end_seq(fy_parser *p) __asm__("FUN_081cf8e0");
void fy_nal_end_stream(fy_parser *p) __asm__("FUN_081cf900");
void fy_nal_filler(fy_parser *p) __asm__("FUN_081cf920");
void fy_nal_slice(fy_parser *p) __asm__("FUN_081cf9a0");
void fy_nal_part_b(fy_parser *p) __asm__("FUN_081cfa00");
void fy_nal_part_c(fy_parser *p) __asm__("FUN_081cfa60");

void fy_nal_sei(fy_parser *p)
{
    fy_sei_msg m;
    fy_ctx *c = &p->ctx;

    do {
        if (c->sei->next(c->x0) == 7)
            fy_sei_payload(p, &m);
    } while (fy_more_rbsp(p));
    fy_trailing(p);
}

void fy_nal_aud(fy_parser *p)
{
    fy_u16(fy_bs(p));
    fy_trailing(p);
}

void fy_nal_end_seq(fy_parser *p)
{
}

void fy_nal_end_stream(fy_parser *p)
{
}

void fy_nal_filler(fy_parser *p)
{
    while (fy_peek8(fy_bs(p)) == 0xff)
        fy_expect(fy_bs(p), 8, 0xff);
    fy_trailing(p);
}

void fy_nal_slice(fy_parser *p)
{
    fy_slice_header(p);
    if (*(int *)((char *)p + 0x4f30))
        return;
    fy_ue(fy_bs(p));
    fy_slice_data(p);
    fy_slice_trailing(p);
}

void fy_nal_part_b(fy_parser *p)
{
    fy_ue(fy_bs(p));
    if (p->ctx.pps->redundant_pic_cnt_present)
        fy_ue(fy_bs(p));
    fy_slice_data(p);
    fy_slice_trailing(p);
}

void fy_nal_part_c(fy_parser *p)
{
    fy_ue(fy_bs(p));
    if (p->ctx.pps->redundant_pic_cnt_present)
        fy_ue(fy_bs(p));
    fy_slice_data(p);
    fy_slice_trailing(p);
}

void fy_slice_trailing(fy_parser *p)
{
    if (!p->ctx.pps->cabac) {
        fy_trailing(p);
        return;
    }
again:
    if (!fy_aligned(fy_bs(p))) {
        fy_expect(fy_bs(p), 1, 0);
        goto again;
    }
again2:
    if (fy_more_rbsp_trailing(p)) {
        fy_expect(fy_bs(p), 16, 0);
        goto again2;
    }
}

void fy_trailing(fy_parser *p)
{
    fy_expect(fy_bs(p), 1, 1);
    while (!fy_aligned(fy_bs(p)))
        fy_expect(fy_bs(p), 1, 0);
}
