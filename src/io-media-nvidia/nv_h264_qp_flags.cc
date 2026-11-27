/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fz_qmb {
    int x0;
    short qp;
};

struct fz_qstate {
    void *sink;
    int pend0;
    short *flags;
    int pend1;
    fz_qmb *mb;
    int pend2;
};

struct fz_qctx {
    char pad0[64];
    fz_qstate st;
};

struct fz_qparser {
    char pad0[68];
    fz_qctx ctx;
};

void fz_check_qp(fz_qparser *p) __asm__("FUN_081d4720");

void fz_check_qp(fz_qparser *p)
{
    fz_qctx *c = &p->ctx;
    short *qp = &c->st.mb->qp;
    if (*qp >= 0 && *qp <= 25)
        *c->st.flags |= 0x100;
    if (c->st.mb->qp < 0)
        *c->st.flags |= 8;
}

void fz_dtor_a(char *p) __asm__("FUN_081ce0a0");
void fz_dtor_b(char *p) __asm__("FUN_081ce460");
void fz_x4360(char *p) __asm__("FUN_081d4360");

void fz_thunk_dtor_a(char *p)
{
    fz_dtor_a(p - 4);
}

void fz_thunk_dtor_b(char *p)
{
    fz_dtor_b(p - 4);
}

void fz_thunk_x4360(char *p)
{
    fz_x4360(p - 4);
}
