/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g08e6ef18(int *, int *) __asm__("FUN_08e71204");
int *f08e6ef18(int *a, int *b) __asm__("FUN_08e6ef18");
int *f08e6ef18(int *a, int *b)
{
    if (a != b) {
        g08e6ef18(a, b);
        a[1] = b[1];
    }
    return a;
}

int g08f6093c(int *, int *) __asm__("FUN_080641d0");
int *f08f6093c(int *a, int *b) __asm__("FUN_08f6093c");
int *f08f6093c(int *a, int *b)
{
    if (a != b) {
        g08f6093c(a, b);
        a[1] = b[1];
    }
    return a;
}

int g08f72b20(int *, int *) __asm__("FUN_080641d0");
int *f08f72b20(int *a, int *b) __asm__("FUN_08f72b20");
int *f08f72b20(int *a, int *b)
{
    if (a != b) {
        g08f72b20(a, b);
        a[1] = b[1];
    }
    return a;
}

int g08fd82bc(int *, int *) __asm__("FUN_08fd71c6");
int *f08fd82bc(int *a, int *b) __asm__("FUN_08fd82bc");
int *f08fd82bc(int *a, int *b)
{
    if (a != b) {
        g08fd82bc(a, b);
        a[4] = b[4];
    }
    return a;
}

int g08fda9b8(int *, int *) __asm__("FUN_080641d0");
int *f08fda9b8(int *a, int *b) __asm__("FUN_08fda9b8");
int *f08fda9b8(int *a, int *b)
{
    if (a != b) {
        g08fda9b8(a, b);
        a[1] = b[1];
    }
    return a;
}
