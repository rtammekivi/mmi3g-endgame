/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
struct gp_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gp_trace gp_trace_obj __asm__("d_083807ac");

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);

void gp_trace_tcf(void) __asm__("FUN_08216b00");
void gp_trace_tcf(void)
{
    if (gp_trace_obj.buf)
        _ZdaPv(gp_trace_obj.buf);
}

struct gp_obj {
    void *vt;
};

__asm__(".set gp_vt_b68c, 0x082bb68c");
extern char gp_vt_b68c[];

void gp_a_d1(gp_obj *p) __asm__("FUN_08216b40");
void gp_a_d1(gp_obj *p)
{
    p->vt = gp_vt_b68c;
}

void gp_a_d0(gp_obj *p) __asm__("FUN_08216b60");
void gp_a_d0(gp_obj *p)
{
    p->vt = gp_vt_b68c;
    _ZdlPv(p);
}

void gp_b_d0(gp_obj *p) __asm__("FUN_08216b80");
void gp_b_d0(gp_obj *p)
{
    p->vt = gp_vt_b68c;
    _ZdlPv(p);
}

void gp_b_d1(gp_obj *p) __asm__("FUN_08216ba0");
void gp_b_d1(gp_obj *p)
{
    p->vt = gp_vt_b68c;
}
