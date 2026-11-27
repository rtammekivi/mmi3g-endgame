/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
struct fp2_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fp2_trace fp2_trace_obj __asm__("d_083807ac");
extern char fp2_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
void fp2_mutex_destroy(void *m) __asm__("FUN_08165400");
void fp2_trace_tcf(void) __asm__("FUN_081924e0");

void fp2_trace_tcf(void)
{
    if (fp2_trace_obj.buf)
        _ZdaPv(fp2_trace_obj.buf);
}

void fp2_mutex_tcf(void)
{
    fp2_mutex_destroy(&fp2_mutex_obj);
}

void fp2_m_0d00(char *p) __asm__("FUN_08190d00");
void fp2_m_14a0(char *p) __asm__("FUN_081914a0");

void fp2_th_2540(char *p)
{
    fp2_m_0d00(p + *(int *)(*(char **)p - 20));
}

void fp2_th_2560(char *p)
{
    fp2_m_0d00(p - 8);
}

void fp2_th_2580(char *p)
{
    fp2_m_14a0(p + *(int *)(*(char **)p - 20));
}

void fp2_th_25a0(char *p)
{
    fp2_m_14a0(p - 8);
}
