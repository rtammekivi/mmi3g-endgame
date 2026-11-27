/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

extern char icallback_vt[] __asm__("d_082ae54c");
extern char h264cb_vt[] __asm__("d_082ae4e8");

int dr_e6de0(char *p) __asm__("FUN_080e6de0");
int dr_e6f00(char *p) __asm__("FUN_080e6f00");
int dr_e6f20(char *p) __asm__("FUN_080e6f20");
int dr_e6f40(char *p) __asm__("FUN_080e6f40");
int dr_e6f60(char *p) __asm__("FUN_080e6f60");
int dr_e6f80(char *p) __asm__("FUN_080e6f80");
int dr_e7060(char *p) __asm__("FUN_080e7060");

int dr_get(char *p, int a, int b, int *c, int *d) __asm__("FUN_080e8ba0");
int dr_get(char *p, int a, int b, int *c, int *d)
{
    *c = 0;
    *d = 0;
    return 1;
}

int t_080e8bc0(char *p, int a, int b, int *c, int *d) __asm__("FUN_080e8bc0");
int t_080e8bc0(char *p, int a, int b, int *c, int *d)
{
    return dr_get(p - 132, a, b, c, d);
}

int dr_ret1(char *p) __asm__("FUN_080e8c00");
int dr_ret1(char *p)
{
    return 1;
}

int t_080e8c20(char *p) __asm__("FUN_080e8c20");
int t_080e8c20(char *p)
{
    return dr_ret1(p - 132);
}

int t_080e8c40(char *p) __asm__("FUN_080e8c40");
int t_080e8c40(char *p)
{
    return dr_e6de0(p - 128);
}

int t_080e8c60(char *p) __asm__("FUN_080e8c60");
int t_080e8c60(char *p)
{
    return dr_e6f00(p - 128);
}

int t_080e8c80(char *p) __asm__("FUN_080e8c80");
int t_080e8c80(char *p)
{
    return dr_e6f20(p - 128);
}

int t_080e8ca0(char *p) __asm__("FUN_080e8ca0");
int t_080e8ca0(char *p)
{
    return dr_e6f40(p - 128);
}

int t_080e8cc0(char *p) __asm__("FUN_080e8cc0");
int t_080e8cc0(char *p)
{
    return dr_e6f60(p - 128);
}

int t_080e8ce0(char *p) __asm__("FUN_080e8ce0");
int t_080e8ce0(char *p)
{
    return dr_e6f80(p - 132);
}

int t_080e8d00(char *p) __asm__("FUN_080e8d00");
int t_080e8d00(char *p)
{
    return dr_e7060(p - 132);
}

void icallback_dtor(void **p) __asm__("FUN_080e8d20");
void icallback_dtor(void **p)
{
    *p = icallback_vt;
}

void icallback_ddtor(void **p) __asm__("FUN_080e8d40");
void icallback_ddtor(void **p)
{
    *p = icallback_vt;
    _ZdlPv(p);
}

int h264cb_ret1(void *p) __asm__("FUN_080e8d60");
int h264cb_ret1(void *p)
{
    return 1;
}

void h264cb_dtor(void **p) __asm__("FUN_080e8d80");
void h264cb_dtor(void **p)
{
    *p = h264cb_vt;
}

void h264cb_ddtor(void **p) __asm__("FUN_080e8da0");
void h264cb_ddtor(void **p)
{
    *p = h264cb_vt;
    _ZdlPv(p);
}
