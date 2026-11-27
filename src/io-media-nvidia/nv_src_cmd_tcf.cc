/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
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
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

void nv_src_cmd_trace_tcf(void) __asm__("FUN_080f7a60");
void nv_src_cmd_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_src_cmd_mutex_tcf(void) __asm__("FUN_080f7aa0");
void nv_src_cmd_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

int nv_src_f71c0(char *p) __asm__("FUN_080f71c0");
int nv_src_f73a0(char *p) __asm__("FUN_080f73a0");
int nv_src_f7720(char *p) __asm__("FUN_080f7720");
int nv_src_process(char *p) __asm__("FUN_080f77c0");

int t_080f7ac0(char *p) __asm__("FUN_080f7ac0");
int t_080f7ac0(char *p)
{
    return nv_src_f71c0(p + *(int *)(*(char **)p - 20));
}

int t_080f7ae0(char *p) __asm__("FUN_080f7ae0");
int t_080f7ae0(char *p)
{
    return nv_src_f71c0(p - 8);
}

int t_080f7b00(char *p) __asm__("FUN_080f7b00");
int t_080f7b00(char *p)
{
    return nv_src_f73a0(p + *(int *)(*(char **)p - 20));
}

int t_080f7b20(char *p) __asm__("FUN_080f7b20");
int t_080f7b20(char *p)
{
    return nv_src_f73a0(p - 8);
}

int t_080f7b40(char *p) __asm__("FUN_080f7b40");
int t_080f7b40(char *p)
{
    return nv_src_f7720(p - 8);
}

int t_080f7b60(char *p) __asm__("FUN_080f7b60");
int t_080f7b60(char *p)
{
    return nv_src_process(p - 8);
}
