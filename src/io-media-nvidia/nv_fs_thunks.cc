/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

int nv_fs_m_1540(char *p, int a, int b, int c, int d) __asm__("FUN_08171540");
int nv_fs_m_1580(char *p, int a, int b, int c) __asm__("nv_fs_m_1580");
__asm__(".set nv_fs_m_1580, FUN_08171540 + 0x40");

int th_08171900(char *p, int a, int b, int c, int d) __asm__("FUN_08171900");
int th_08171900(char *p, int a, int b, int c, int d)
{
    return nv_fs_m_1540(p + *(int *)(*(char **)p - 44), a, b, c, d);
}

int th_08171940(char *p, int a, int b, int c)
{
    return nv_fs_m_1580(p + *(int *)(*(char **)p - 100), a, b, c);
}

void nv_fs_unk_dtor(void **p)
{
    *p = (void *)0x082a689c;
}

void nv_fs_unk_ddtor(void **p)
{
    *p = (void *)0x082a689c;
    _ZdlPv(p);
}

void nv_fs_dtor2(void **p)
{
    *p = (void *)0x082b6b24;
}

void nv_fs_ddtor2(void **p)
{
    *p = (void *)0x082b6b24;
    _ZdlPv(p);
}
