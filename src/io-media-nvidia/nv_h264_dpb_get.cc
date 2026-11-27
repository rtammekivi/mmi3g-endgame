/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gc_dpb;

struct gc_fs {
    int flags;
    int ref_t;
    int ref_b;
    int x12;
    int x16;
    int x20;
    int out_t;
    int out_b;
    int x32;
    int x36;
    int x40;
    int poc_t;
    int poc_b;
    int poc;
    char pad56[84 - 56];
    int x84;
};

struct gc_dpb_vt {
    int (*f[30])(gc_dpb *d, unsigned int i);
};

struct gc_dpb {
    gc_dpb_vt *vt;
    char pad4[0x43c - 4];
    int s0;
    int s4;
    int s8;
    char pad448[0xdb4 - 0x448];
    int no_ref;
    int mmco;
    char padbc[0x103c - 0xdbc];
    int idr;
    int field;
    int nal_type;
    int hc;
    int count;
    gc_fs fs[17];
    gc_fs *cur;
    int x162c;
    int out_idx;
};

void gc_dpb_sliding(gc_dpb *d) __asm__("FUN_081df360");
void gc_dpb_mmco(gc_dpb *d) __asm__("FUN_081df4e0");

int gc_dpb_set_x84(gc_dpb *d, unsigned int i) __asm__("FUN_081de8e0");
int gc_dpb_out_idx(gc_dpb *d) __asm__("FUN_081de920");
int gc_dpb_flags(gc_dpb *d, unsigned int i) __asm__("FUN_081de940");
int gc_dpb_out_state(gc_dpb *d, unsigned int i) __asm__("FUN_081de960");
int gc_dpb_poc(gc_dpb *d, unsigned int i) __asm__("FUN_081de9a0");
int gc_dpb_field_poc(gc_dpb *d, unsigned int i, int bottom) __asm__("FUN_081de9c0");
int gc_dpb_poc_t(gc_dpb *d, unsigned int i) __asm__("FUN_081dea00");
int gc_dpb_poc_b(gc_dpb *d, unsigned int i) __asm__("FUN_081dea20");
int gc_dpb_x40(gc_dpb *d, unsigned int i) __asm__("FUN_081dea40");
int gc_dpb_x16(gc_dpb *d, unsigned int i) __asm__("FUN_081deaa0");
int gc_dpb_is_out1(gc_dpb *d, unsigned int i) __asm__("FUN_081deac0");
int gc_dpb_is_out2(gc_dpb *d, unsigned int i) __asm__("FUN_081deb20");
int gc_dpb_field_out2(gc_dpb *d, unsigned int i, int bottom) __asm__("FUN_081deb80");
int gc_dpb_x32(gc_dpb *d, unsigned int i) __asm__("FUN_081debc0");
int gc_dpb_structure(gc_dpb *d, unsigned int i) __asm__("FUN_081debe0");
void gc_dpb_mark(gc_dpb *d) __asm__("FUN_081dec40");

int gc_dpb_set_x84(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return 0x8000000a;
    d->fs[i].x84 = 0;
    return 0;
}

int gc_dpb_out_idx(gc_dpb *d)
{
    return d->out_idx;
}

int gc_dpb_flags(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return -1;
    return d->fs[i].flags;
}

int gc_dpb_out_state(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return -1;
    return ((d->fs[i].out_b != 0) << 1) | (d->fs[i].out_t != 0);
}

int gc_dpb_poc(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return -1;
    return d->fs[i].poc;
}

int gc_dpb_field_poc(gc_dpb *d, unsigned int i, int bottom)
{
    if (i > 16)
        return -1;
    if (bottom)
        return d->fs[i].poc_b;
    return d->fs[i].poc_t;
}

int gc_dpb_poc_t(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return -1;
    return d->fs[i].poc_t;
}

int gc_dpb_poc_b(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return -1;
    return d->fs[i].poc_b;
}

int gc_dpb_x40(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return -1;
    if (d->vt->f[24](d, i))
        return d->fs[i].x40;
    return d->fs[i].x36;
}

int gc_dpb_x16(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return 0;
    return d->fs[i].x16;
}

int gc_dpb_is_out1(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return 0;
    int r = 0;
    if (d->fs[i].out_t == 1 || d->fs[i].out_b == 1)
        r = 1;
    return r;
}

int gc_dpb_is_out2(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return 0;
    int r = 0;
    if (d->fs[i].out_b == 2 || d->fs[i].out_t == 2)
        r = 1;
    return r;
}

int gc_dpb_field_out2(gc_dpb *d, unsigned int i, int bottom)
{
    if (i > 16)
        return 0;
    if (bottom)
        return d->fs[i].out_b == 2;
    return d->fs[i].out_t == 2;
}

int gc_dpb_x32(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return 0;
    return d->fs[i].x32;
}

int gc_dpb_structure(gc_dpb *d, unsigned int i)
{
    if (i > 16)
        return 0;
    int f = d->fs[i].flags;
    if (f == 1)
        return 1;
    if (f == 2)
        return 2;
    if (f == 3)
        return d->fs[i].x20 ? 3 : 4;
    return 0;
}

void gc_dpb_mark(gc_dpb *d)
{
    if (d->nal_type == 5) {
        for (int i = 0; i < d->count; i++) {
            d->fs[i].out_t = 0;
            d->fs[i].out_b = 0;
        }
        if (!d->no_ref) {
            if (!d->s4 || !d->s8)
                d->cur->out_t = 1;
            if (!d->s4 || d->s8)
                d->cur->out_b = 1;
            d->x162c = -1;
        } else {
            if (!d->s4 || !d->s8)
                d->cur->out_t = 2;
            if (!d->s4 || d->s8)
                d->cur->out_b = 2;
            d->cur->x40 = 0;
            d->x162c = 0;
        }
        return;
    }
    if (!d->mmco)
        gc_dpb_sliding(d);
    else
        gc_dpb_mmco(d);
    if ((!d->s4 || !d->s8) && !d->cur->out_t)
        d->cur->out_t = 1;
    if ((!d->s4 || d->s8) && !d->cur->out_b)
        d->cur->out_b = 1;
}
