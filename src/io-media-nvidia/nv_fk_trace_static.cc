/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
extern "C" int atexit(void (*fn)(void));
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

struct fk_static_obj {
    int x[1];
};

extern fk_static_obj fk_static_obj_inst __asm__("d_083823b0");
extern char fk_static_guard __asm__("d_083823a8");

void fk_static_obj_ctor(fk_static_obj *o) __asm__("FUN_0817a420");
void fk_static_obj_tcf(void) __asm__("FUN_0817b600");

int fk_src_f9420(char *p) __asm__("FUN_08179420");
int fk_src_f95c0(char *p) __asm__("FUN_081795c0");
int fk_src_f9a80(char *p) __asm__("FUN_08179a80");

void fk_trace_tcf(void) __asm__("FUN_0817a080");
void fk_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void fk_mutex_tcf(void) __asm__("FUN_0817a0c0");
void fk_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

int fk_t_0817a0e0(char *p) __asm__("FUN_0817a0e0");
int fk_t_0817a0e0(char *p)
{
    return fk_src_f9420(p + *(int *)(*(char **)p - 20));
}

int fk_t_0817a100(char *p) __asm__("FUN_0817a100");
int fk_t_0817a100(char *p)
{
    return fk_src_f9420(p - 12);
}

int fk_t_0817a120(char *p) __asm__("FUN_0817a120");
int fk_t_0817a120(char *p)
{
    return fk_src_f9420(p - 4);
}

int fk_t_0817a140(char *p) __asm__("FUN_0817a140");
int fk_t_0817a140(char *p)
{
    return fk_src_f95c0(p + *(int *)(*(char **)p - 20));
}

int fk_t_0817a160(char *p) __asm__("FUN_0817a160");
int fk_t_0817a160(char *p)
{
    return fk_src_f95c0(p - 12);
}

int fk_t_0817a180(char *p) __asm__("FUN_0817a180");
int fk_t_0817a180(char *p)
{
    return fk_src_f95c0(p - 4);
}

int fk_t_0817a1a0(char *p) __asm__("FUN_0817a1a0");
int fk_t_0817a1a0(char *p)
{
    return fk_src_f9a80(p - 12);
}

fk_static_obj *fk_static_get(void) __asm__("FUN_0817a1c0");
fk_static_obj *fk_static_get(void)
{
    if (__builtin_expect(fk_static_guard == 0, 0)) {
        fk_static_obj_ctor(&fk_static_obj_inst);
        fk_static_guard = 1;
        atexit(fk_static_obj_tcf);
    }
    return &fk_static_obj_inst;
}
