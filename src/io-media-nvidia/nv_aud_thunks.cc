/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
struct fp_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fp_trace fp_trace_obj __asm__("d_083807ac");
extern char fp_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);
void fp_mutex_destroy(void *m) __asm__("FUN_08165400");

void fp_f_08186f00(char *p) __asm__("FUN_08186f00");
void fp_f_08187200(char *p) __asm__("FUN_08187200");
void fp_f_0818b820(char *p) __asm__("FUN_0818b820");
void fp_f_0818b8c0(char *p) __asm__("FUN_0818b8c0");
void fp_m_b8e0(char *p) __asm__("fp_m_b8e0");
void fp_m_b900(char *p) __asm__("fp_m_b900");
void fp_f_0818b920(char *p) __asm__("FUN_0818b920");
void fp_m_b940(char *p) __asm__("fp_m_b940");
void fp_f_0818b980(char *p) __asm__("FUN_0818b980");
void fp_f_0818b9a0(char *p) __asm__("FUN_0818b9a0");
void fp_f_0818b9c0(char *p) __asm__("FUN_0818b9c0");
void fp_f_0818b9e0(char *p) __asm__("FUN_0818b9e0");
void fp_f_0818ba00(char *p) __asm__("FUN_0818ba00");
void fp_f_0818ba20(char *p) __asm__("FUN_0818ba20");
void fp_m_ba40(char *p) __asm__("fp_m_ba40");
void fp_f_0818ba60(char *p) __asm__("FUN_0818ba60");
void fp_f_0818ba80(char *p) __asm__("FUN_0818ba80");
void fp_f_0818baa0(char *p) __asm__("FUN_0818baa0");
__asm__(".set fp_m_b8e0, FUN_0818b8c0 + 0x20");
__asm__(".set fp_m_b900, FUN_0818b8c0 + 0x40");
__asm__(".set fp_m_b940, FUN_0818b920 + 0x20");
__asm__(".set fp_m_ba40, FUN_0818ba20 + 0x20");

void fp_trace_tcf(void) __asm__("FUN_0818c180");
void fp_trace_tcf(void)
{
    if (fp_trace_obj.buf)
        _ZdaPv(fp_trace_obj.buf);
}

void fp_mutex_tcf(void)
{
    fp_mutex_destroy(&fp_mutex_obj);
}

void fp_th_0(char *p)
{
    fp_f_08186f00(p - 20);
}

void fp_th_1(char *p)
{
    fp_f_08186f00(p - 16);
}

void fp_th_2(char *p)
{
    fp_f_08186f00(p - 12);
}

void fp_th_3(char *p)
{
    fp_f_08186f00(p - 8);
}

void fp_th_4(char *p)
{
    fp_f_08186f00(p - 4);
}

void fp_th_5(char *p)
{
    fp_f_08187200(p - 20);
}

void fp_th_6(char *p)
{
    fp_f_08187200(p - 16);
}

void fp_th_7(char *p)
{
    fp_f_08187200(p - 12);
}

void fp_th_8(char *p)
{
    fp_f_08187200(p - 8);
}

void fp_th_9(char *p)
{
    fp_f_08187200(p - 4);
}

void fp_th_10(char *p)
{
    fp_f_0818b820(p - 4);
}

void fp_th_11(char *p)
{
    fp_f_0818b8c0(p - 4);
}

void fp_th_12(char *p)
{
    fp_m_b8e0(p - 4);
}

void fp_th_13(char *p)
{
    fp_m_b900(p - 4);
}

void fp_th_14(char *p)
{
    fp_f_0818b920(p - 4);
}

void fp_th_15(char *p)
{
    fp_m_b940(p - 8);
}

void fp_th_16(char *p)
{
    fp_f_0818b980(p - 16);
}

void fp_th_17(char *p)
{
    fp_f_0818b9a0(p - 16);
}

void fp_th_18(char *p)
{
    fp_f_0818b9c0(p - 16);
}

void fp_th_19(char *p)
{
    fp_f_0818b9e0(p - 12);
}

void fp_th_20(char *p)
{
    fp_f_0818ba00(p - 12);
}

void fp_th_21(char *p)
{
    fp_f_0818ba20(p - 12);
}

void fp_th_22(char *p)
{
    fp_m_ba40(p - 12);
}

void fp_th_23(char *p)
{
    fp_f_0818ba60(p - 20);
}

void fp_th_24(char *p)
{
    fp_f_0818ba80(p - 20);
}

void fp_th_25(char *p)
{
    fp_f_0818baa0(p - 20);
}

void fp_dtor_082b8a80(void **p)
{
    *p = (void *)0x082b8a80;
}

void fp_ddtor_082b8a80(void **p)
{
    *p = (void *)0x082b8a80;
    _ZdlPv(p);
}

void fp_dtor_082b89cc(void **p)
{
    *p = (void *)0x082b89cc;
}

void fp_ddtor_082b89cc(void **p)
{
    *p = (void *)0x082b89cc;
    _ZdlPv(p);
}

void fp_dtor_082b898c(void **p)
{
    *p = (void *)0x082b898c;
}

void fp_ddtor_082b898c(void **p)
{
    *p = (void *)0x082b898c;
    _ZdlPv(p);
}

int fp_ret0_a(void *p)
{
    return 0;
}

int fp_ret0_b(void *p)
{
    return 0;
}

void fp_dtor_082b896c(void **p)
{
    *p = (void *)0x082b896c;
}

void fp_ddtor_082b896c(void **p)
{
    *p = (void *)0x082b896c;
    _ZdlPv(p);
}

void fp_dtor_082b8950(void **p)
{
    *p = (void *)0x082b8950;
}

void fp_ddtor_082b8950(void **p)
{
    *p = (void *)0x082b8950;
    _ZdlPv(p);
}
