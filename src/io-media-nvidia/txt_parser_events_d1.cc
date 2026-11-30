/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void tb_dtor(void **p) __asm__("FUN_08272bc0");
void tb_dtor(void **p)
{
    *p = (void *)0x082c134c;
}
