/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct hc_conv {
    void *vt;
};

hc_conv *hc_conv_new_a() __asm__("FUN_082862a0");
hc_conv *hc_conv_new_b() __asm__("FUN_08286280");

extern void *const hc_pred_vt[] __asm__("hc_vp1_pred_vt");
extern void *const hc_pred_base_vt[] __asm__("hc_vp1_pred_base_vt");
__asm__(".set hc_vp1_pred_vt, d_082bf5f7 + 0x319\n"
        ".set hc_vp1_pred_base_vt, d_082bf962 + 0xa");

struct hc_conv_slot {
    int pad;
    hc_conv *conv;
};

struct hc_pred {
    void *const *vt;
    char pad04[124 - 4];
    hc_conv_slot slot;
    char pad84[152 - 132];
    unsigned param[11];
};

void hc_pred_dtor2(hc_pred *p) __asm__("FUN_0824dd40");
void hc_pred_dtor2(hc_pred *p)
{
    p->vt = hc_pred_vt;
    delete p->slot.conv;
    p->vt = hc_pred_base_vt;
}

void hc_pred_dtor1(hc_pred *p) __asm__("FUN_0824dd80");
void hc_pred_dtor1(hc_pred *p)
{
    p->vt = hc_pred_vt;
    delete p->slot.conv;
    p->vt = hc_pred_base_vt;
}

void hc_pred_dtor0(hc_pred *p) __asm__("FUN_0824ddc0");
void hc_pred_dtor0(hc_pred *p)
{
    p->vt = hc_pred_vt;
    delete p->slot.conv;
    p->vt = hc_pred_base_vt;
    operator delete(p);
}

void hc_pred_set(hc_pred *g, int idx, unsigned val) __asm__("FUN_0824de00");
void hc_pred_set(hc_pred *g, int idx, unsigned val)
{
    if (idx == 9) {
        if (g->param[9] == 0 && (val & 1)) {
            hc_conv_slot *s = &g->slot;
            if (s->conv)
                delete s->conv;
            s->conv = hc_conv_new_a();
        } else if (val == 0 && (g->param[idx] & 1)) {
            hc_conv_slot *s = &g->slot;
            if (s->conv)
                delete s->conv;
            s->conv = hc_conv_new_b();
        }
    }
    g->param[idx] = val;
}
