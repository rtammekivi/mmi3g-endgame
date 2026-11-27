/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

extern char cb_a_vt[] __asm__("d_082ae8b8");
extern char cb_b_vt[] __asm__("d_082ae878");

int se_9d40(char *p, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j) __asm__("FUN_080e9d40");
int se_a0a0(char *p, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j) __asm__("FUN_080ea0a0");
int se_a420(char *p) __asm__("FUN_080ea420");
int se_a4a0(char *p) __asm__("FUN_080ea4a0");
int se_a4c0(char *p) __asm__("FUN_080ea4c0");
int se_a4e0(char *p) __asm__("FUN_080ea4e0");
int se_a500(char *p) __asm__("FUN_080ea500");
int se_a520(char *p) __asm__("FUN_080ea520");
int se_a540(char *p) __asm__("FUN_080ea540");
int se_a560(char *p) __asm__("FUN_080ea560");
int se_a580(char *p) __asm__("FUN_080ea580");
int se_a5a0(char *p, int a, int b, int c, long long d) __asm__("FUN_080ea5a0");

int t_080eae00(char *p, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j) __asm__("FUN_080eae00");
int t_080eae00(char *p, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    return se_9d40(p - 128, a, b, c, d, e, f, g, h, i, j);
}

int t_080eae40(char *p, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j) __asm__("FUN_080eae40");
int t_080eae40(char *p, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    return se_a0a0(p - 128, a, b, c, d, e, f, g, h, i, j);
}

int t_080eae80(char *p) __asm__("FUN_080eae80");
int t_080eae80(char *p)
{
    return se_a420(p - 128);
}

int t_080eaea0(char *p) __asm__("FUN_080eaea0");
int t_080eaea0(char *p)
{
    return se_a4a0(p - 128);
}

int t_080eaec0(char *p) __asm__("FUN_080eaec0");
int t_080eaec0(char *p)
{
    return se_a4c0(p - 128);
}

int t_080eaee0(char *p) __asm__("FUN_080eaee0");
int t_080eaee0(char *p)
{
    return se_a4e0(p - 128);
}

int t_080eaf00(char *p) __asm__("FUN_080eaf00");
int t_080eaf00(char *p)
{
    return se_a500(p - 128);
}

int t_080eaf20(char *p) __asm__("FUN_080eaf20");
int t_080eaf20(char *p)
{
    return se_a520(p - 128);
}

int t_080eaf40(char *p) __asm__("FUN_080eaf40");
int t_080eaf40(char *p)
{
    return se_a540(p - 128);
}

int t_080eaf60(char *p) __asm__("FUN_080eaf60");
int t_080eaf60(char *p)
{
    return se_a560(p - 128);
}

int t_080eaf80(char *p) __asm__("FUN_080eaf80");
int t_080eaf80(char *p)
{
    return se_a580(p - 128);
}

int t_080eafa0(char *p, int a, int b, int c, long long d) __asm__("FUN_080eafa0");
int t_080eafa0(char *p, int a, int b, int c, long long d)
{
    return se_a5a0(p - 128, a, b, c, d);
}

void cb_a_dtor(void **p) __asm__("FUN_080eafc0");
void cb_a_dtor(void **p)
{
    *p = cb_a_vt;
}

void cb_a_ddtor(void **p) __asm__("FUN_080eafe0");
void cb_a_ddtor(void **p)
{
    *p = cb_a_vt;
    _ZdlPv(p);
}

void cb_b_dtor(void **p) __asm__("FUN_080eb000");
void cb_b_dtor(void **p)
{
    *p = cb_b_vt;
}

void cb_b_ddtor(void **p) __asm__("FUN_080eb020");
void cb_b_ddtor(void **p)
{
    *p = cb_b_vt;
    _ZdlPv(p);
}
