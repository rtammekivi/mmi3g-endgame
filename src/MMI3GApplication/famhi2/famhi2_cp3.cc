/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int c08f6cbc8(char *, char *) __asm__("FUN_080641d0");
char *f08f6cbc8(char *a, char *b) __asm__("FUN_08f6cbc8");
char *f08f6cbc8(char *a, char *b)
{
    if (b != a) {
        c08f6cbc8(a, b);
        c08f6cbc8(a + 4, b + 4);
    }
    return a;
}

int c08f6f4c8(char *, char *) __asm__("FUN_080b1208");
char *f08f6f4c8(char *a, char *b) __asm__("FUN_08f6f4c8");
char *f08f6f4c8(char *a, char *b)
{
    if (b != a) {
        c08f6f4c8(a, b);
        c08f6f4c8(a + 16, b + 16);
    }
    return a;
}

int c08f7c098(char *, char *) __asm__("FUN_080641d0");
char *f08f7c098(char *a, char *b) __asm__("FUN_08f7c098");
char *f08f7c098(char *a, char *b)
{
    if (b != a) {
        c08f7c098(a, b);
        c08f7c098(a + 4, b + 4);
    }
    return a;
}
