/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct he_conv {
    void *vt;
};

he_conv *he_conv_new_a() __asm__("FUN_082862a0");
he_conv *he_conv_new_b() __asm__("FUN_08286280");

struct he_conv_slot {
    char pad[24];
    int w;
    int h;
    char pad20[52 - 32];
    he_conv *conv;
};

struct he_gdc {
    void *vt;
    int a;
    int b;
    char pad0c[0xb0 - 12];
    int c;
    int d;
    int x;
    int y;
    int z;
    unsigned param[11];
    char pad_f0[0x23c - 0xf0];
    he_conv_slot slot;
};

void he_gdc_set(he_gdc *g, int idx, unsigned val) __asm__("FUN_08252240");

void he_gdc_set(he_gdc *g, int idx, unsigned val)
{
    if (idx == 9) {
        if (g->param[9] == 0 && (val & 1)) {
            he_conv_slot *s = &g->slot;
            if (s->conv)
                delete s->conv;
            s->conv = he_conv_new_a();
        } else if (val == 0 && (g->param[idx] & 1)) {
            he_conv_slot *s = &g->slot;
            if (s->conv)
                delete s->conv;
            s->conv = he_conv_new_b();
        }
    }
    g->param[idx] = val;
}

void he_gdc_nop(he_gdc *g)
{
}

int he_gdc_set_xyz(he_gdc *g, int x, int y, int z)
{
    g->x = x;
    g->y = y;
    g->z = z;
    return 0;
}

void he_gdc_set_size(he_gdc *g, int w, int h)
{
    g->slot.w = w;
    g->slot.h = h;
}

void he_gdc_set_ab(he_gdc *g, int a, int b)
{
    g->a = a;
    g->b = b;
}

void he_gdc_set_cd(he_gdc *g, int c, int d)
{
    g->c = c;
    g->d = d;
}
