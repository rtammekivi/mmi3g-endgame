/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");
extern char nv_static_obj __asm__("d_0838099c");

void _ZdaPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");
void nv_static_dtor(void *o) __asm__("FUN_08097cc0");
void nv_static_dtor_del(void *o) __asm__("FUN_08098040");
void nv_dtor_083e0(void *o) __asm__("FUN_080983e0");

void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_mutex_tcf(void) __asm__("FUN_080a0d60");
void nv_static_tcf(void) __asm__("FUN_080a0d80");
void t_080a0da0(char *p) __asm__("FUN_080a0da0");
void t_080a0dc0(char *p) __asm__("FUN_080a0dc0");
void t_080a0de0(char *p) __asm__("FUN_080a0de0");
void t_080a0e00(char *p) __asm__("FUN_080a0e00");
void t_080a0e20(char *p) __asm__("FUN_080a0e20");
void t_080a0e40(char *p) __asm__("FUN_080a0e40");
void t_080a0e60(char *p) __asm__("FUN_080a0e60");
void t_080a0e80(char *p) __asm__("FUN_080a0e80");
void t_080a0ea0(char *p) __asm__("FUN_080a0ea0");
void t_080a0ec0(char *p) __asm__("FUN_080a0ec0");
void t_080a0ee0(char *p) __asm__("FUN_080a0ee0");

void nv_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

void nv_static_tcf(void)
{
    nv_static_dtor(&nv_static_obj);
}

void t_080a0da0(char *p)
{
    nv_static_dtor(p - 200);
}

void t_080a0dc0(char *p)
{
    nv_static_dtor(p - 88);
}

void t_080a0de0(char *p)
{
    nv_static_dtor(p - 12);
}

void t_080a0e00(char *p)
{
    nv_static_dtor(p - 8);
}

void t_080a0e20(char *p)
{
    nv_static_dtor(p - 4);
}

void t_080a0e40(char *p)
{
    nv_static_dtor_del(p - 200);
}

void t_080a0e60(char *p)
{
    nv_static_dtor_del(p - 88);
}

void t_080a0e80(char *p)
{
    nv_static_dtor_del(p - 12);
}

void t_080a0ea0(char *p)
{
    nv_static_dtor_del(p - 8);
}

void t_080a0ec0(char *p)
{
    nv_static_dtor_del(p - 4);
}

void t_080a0ee0(char *p)
{
    nv_dtor_083e0(p - 88);
}
