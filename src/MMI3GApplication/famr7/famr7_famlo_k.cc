/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int find09038f2c(char *l, const short &k) __asm__("FUN_09038ee8");
int *at09038f2c(char *l, int i) __asm__("FUN_09038c08");
int f09038f2c(char *p, short k) __asm__("FUN_09038f2c");
int f09038f2c(char *p, short k)
{
    int r = 0;
    int i = find09038f2c(p + 32, k);
    if (i != -1)
        r = at09038f2c(p + 32, i)[1];
    return r;
}

int find09047c18(char *l, const short &k) __asm__("FUN_09047bd4");
int *at09047c18(char *l, int i) __asm__("FUN_09046d20");
int f09047c18(char *p, short k) __asm__("FUN_09047c18");
int f09047c18(char *p, short k)
{
    int r = 0;
    int i = find09047c18(p + 92, k);
    if (i != -1)
        r = at09047c18(p + 92, i)[1];
    return r;
}
