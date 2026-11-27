/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
extern "C" void _ZdaPv(void *p);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");

void gm_trace_tcf(void) __asm__("FUN_0820b8a0");
void gm_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

__asm__(".set gm_vt_b7a8, 0x082bb7a8");
__asm__(".set gm_vt_b72c, 0x082bb72c");
extern char gm_vt_b7a8[];
extern char gm_vt_b72c[];

struct gm_cb {
    void *vt0;
    void *vt4;
};

struct gm_cb1 {
    void *vt0;
};

void gm_cb_ddtor(gm_cb *p) __asm__("FUN_0820b8e0");
void gm_cb_ddtor(gm_cb *p)
{
    p->vt4 = gm_vt_b72c;
    p->vt0 = gm_vt_b7a8;
    operator delete(p);
}

void gm_cb_ddtor_thunk(char *p) __asm__("FUN_0820b900");
void gm_cb_ddtor_thunk(char *p)
{
    gm_cb_ddtor((gm_cb *)(p - 4));
}

void gm_cb_dtor(gm_cb *p) __asm__("FUN_0820b920");
void gm_cb_dtor(gm_cb *p)
{
    p->vt4 = gm_vt_b72c;
    p->vt0 = gm_vt_b7a8;
}

void gm_cb_dtor_thunk(char *p) __asm__("FUN_0820b940");
void gm_cb_dtor_thunk(char *p)
{
    gm_cb_dtor((gm_cb *)(p - 4));
}

void gm_cb1_ddtor(gm_cb1 *p) __asm__("FUN_0820b960");
void gm_cb1_ddtor(gm_cb1 *p)
{
    p->vt0 = gm_vt_b7a8;
    operator delete(p);
}

void gm_cb1_dtor(gm_cb1 *p) __asm__("FUN_0820b980");
void gm_cb1_dtor(gm_cb1 *p)
{
    p->vt0 = gm_vt_b7a8;
}
