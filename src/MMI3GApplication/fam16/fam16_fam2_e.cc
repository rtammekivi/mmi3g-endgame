/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g086bcd5c(int *, int *) __asm__("FUN_080641d0");
int *f086bcd5c(int *a, int *b) __asm__("FUN_086bcd5c");
int *f086bcd5c(int *a, int *b)
{
    if (a != b) {
        g086bcd5c(a, b);
        a[1] = b[1];
    }
    return a;
}

int g086ec9f8(int *, int *) __asm__("FUN_08609dd0");
int *f086ec9f8(int *a, int *b) __asm__("FUN_086ec9f8");
int *f086ec9f8(int *a, int *b)
{
    if (a != b) {
        g086ec9f8(a, b);
        a[3] = b[3];
    }
    return a;
}

int g08822b90(int *, int *) __asm__("FUN_08822b50");
int *f08822b90(int *a, int *b) __asm__("FUN_08822b90");
int *f08822b90(int *a, int *b)
{
    if (a != b) {
        g08822b90(a, b);
        a[5] = b[5];
    }
    return a;
}
