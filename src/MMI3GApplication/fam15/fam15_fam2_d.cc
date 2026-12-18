/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int *g08d149fc(int *, int *) __asm__("FUN_08d149bc");
int *f08d149fc(int *a, int *b) __asm__("FUN_08d149fc");
int *f08d149fc(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g08d149fc(a + 1, b);
    }
    return a;
}

int *g08de368c(int *, int *) __asm__("FUN_08de364c");
int *f08de368c(int *a, int *b) __asm__("FUN_08de368c");
int *f08de368c(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g08de368c(a + 1, b);
    }
    return a;
}

int *g08f5b56c(int *, int *) __asm__("FUN_083287dc");
int *f08f5b56c(int *a, int *b) __asm__("FUN_08f5b56c");
int *f08f5b56c(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g08f5b56c(a + 1, b);
    }
    return a;
}

int *g0930bc1c(int *, int *) __asm__("FUN_0930bbdc");
int *f0930bc1c(int *a, int *b) __asm__("FUN_0930bc1c");
int *f0930bc1c(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g0930bc1c(a + 1, b);
    }
    return a;
}

int *g093335d0(int *, int *) __asm__("FUN_09333590");
int *f093335d0(int *a, int *b) __asm__("FUN_093335d0");
int *f093335d0(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g093335d0(a + 1, b);
    }
    return a;
}

int *g093503d0(int *, int *) __asm__("FUN_09350390");
int *f093503d0(int *a, int *b) __asm__("FUN_093503d0");
int *f093503d0(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g093503d0(a + 1, b);
    }
    return a;
}
