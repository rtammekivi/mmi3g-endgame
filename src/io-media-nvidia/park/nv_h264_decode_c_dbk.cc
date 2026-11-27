/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
void operator delete(void *p) throw();

extern const char gd_decode_c_vt[] __asm__("d_082bb18c");

struct gd_mbi {
    char pad0[6];
    unsigned char field;
    char pad7[12 - 7];
    signed char top;
    signed char topf;
    signed char left;
    signed char leftf;
    char pad10[44 - 16];
    short nb_a;
    short nb_b;
    short nb_c;
    char pad32[52 - 50];
    const void *tab;
    char pad38[0x1c4 - 56];
};

struct gd_member {
    void Destroy() __asm__("FUN_081e0680");
};

struct gd_dec {
    const void *vt;
    int x4;
    int x8;
    gd_member m;
};

void gd_dbk_setup(void *self, unsigned mb, void *x, gd_mbi *mbs) __asm__("FUN_081e8360");
void gd_decode_c_dtor1(gd_dec *d) __asm__("FUN_081e84c0");
void gd_decode_c_dtor0(gd_dec *d) __asm__("FUN_081e84e0");

static inline bool gd_is_frame(gd_mbi *m)
{
    return m->field == 0;
}

void gd_dbk_setup(void *self, unsigned mb, void *x, gd_mbi *mbs)
{
    gd_mbi *m = &mbs[mb];
    m->top = 0;
    m->left = 0;
    m->topf = 1;
    m->leftf = 1;
    m->tab = (const void *)0x0837995c;
    int afr = 0;
    if (m->nb_a >= 0 && mbs[m->nb_a].field == 0)
        afr = 1;
    int topmb = (mb & 1) ^ 1;
    if (gd_is_frame(m)) {
        if (topmb) {
            if (!afr)
                m->tab = (const void *)0x0837996c;
            m->top = 1;
            m->left = 1;
        } else {
            m->tab = afr ? (const void *)0x0837997c : (const void *)0x0837998c;
            m->top = -1;
            m->left = -1;
        }
    } else if (topmb) {
        if (afr)
            m->tab = (const void *)0x0837999c;
        if (m->nb_b >= 0 && mbs[m->nb_b].field == 0) {
            m->top = 1;
            m->topf = 2;
        }
        if (m->nb_c >= 0 && mbs[m->nb_c].field == 0) {
            m->left = 1;
            m->leftf = 2;
        }
    } else {
        m->tab = afr ? (const void *)0x0837999c : (const void *)0x083799ac;
        m->top = 1;
        m->left = 1;
    }
}

void gd_decode_c_dtor1(gd_dec *d)
{
    d->vt = gd_decode_c_vt + 8;
    d->m.Destroy();
}

void gd_decode_c_dtor0(gd_dec *d)
{
    d->vt = gd_decode_c_vt + 8;
    d->m.Destroy();
    operator delete(d);
}
