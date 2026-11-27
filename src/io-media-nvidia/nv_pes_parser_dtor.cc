/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

void pes_dtor1(void **p) __asm__("FUN_080dc920");
void pes_dtor1(void **p)
{
    *p = (void *)0x082ad49c;
}

void pes_dtor2(void **p) __asm__("FUN_080dc940");
void pes_dtor2(void **p)
{
    *p = (void *)0x082ad49c;
}

void pes_dtor3(void **p) __asm__("FUN_080dc960");
void pes_dtor3(void **p)
{
    *p = (void *)0x082ad49c;
}

void pes_ddtor(void **p) __asm__("FUN_080dc980");
void pes_ddtor(void **p)
{
    *p = (void *)0x082ad49c;
    _ZdlPv(p);
}
