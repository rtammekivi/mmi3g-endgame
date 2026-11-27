/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int nv_vs_release_impl(char *p) __asm__("FUN_08168720");

int nv_vs_release(char *p) __asm__("FUN_080e12e0");
int nv_vs_release(char *p)
{
    return nv_vs_release_impl(p);
}
