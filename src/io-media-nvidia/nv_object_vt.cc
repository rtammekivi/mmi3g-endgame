/* asmtree-cflags: -O0 -fomit-frame-pointer */
void nv_set_vt(void **p) __asm__("FUN_0804f888");

void nv_set_vt(void **p)
{
    *p = (void *)0x08298158;
}
