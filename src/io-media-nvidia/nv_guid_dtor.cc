/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

void fn_guid_dtor1(void **p) __asm__("FUN_08183de0");
void fn_guid_dtor1(void **p)
{
    *p = (void *)0x082b8448;
}

void fn_guid_vtt2(void **p, void **vtt)
{
    void *v = vtt[0];
    *p = v;
    *(void **)((char *)p + *(int *)((char *)v - 28)) = vtt[1];
}

void fn_guid_dtor2(void **p) __asm__("FUN_08183e20");
void fn_guid_dtor2(void **p)
{
    *p = (void *)0x082b84a0;
}

void fn_guid_ddtor(void **p)
{
    *p = (void *)0x082b84a0;
    _ZdlPv(p);
}
