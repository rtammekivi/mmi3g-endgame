/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int *g085eb5e0(int *, int *) __asm__("FUN_085ef96c");
int *f085eb5e0(int *a, int *b) __asm__("FUN_085eb5e0");
int *f085eb5e0(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g085eb5e0(a + 1, b);
    }
    return a;
}

int *g085eb8a0(int *, int *) __asm__("FUN_085ef0f4");
int *f085eb8a0(int *a, int *b) __asm__("FUN_085eb8a0");
int *f085eb8a0(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g085eb8a0(a + 1, b);
    }
    return a;
}

int *g085ebb64(int *, int *) __asm__("FUN_085edd50");
int *f085ebb64(int *a, int *b) __asm__("FUN_085ebb64");
int *f085ebb64(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g085ebb64(a + 1, b);
    }
    return a;
}

int *g085eeca8(int *, int *) __asm__("FUN_085f02bc");
int *f085eeca8(int *a, int *b) __asm__("FUN_085eeca8");
int *f085eeca8(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g085eeca8(a + 1, b);
    }
    return a;
}
