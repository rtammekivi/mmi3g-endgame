/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char **get090481d4(void *, int) __asm__("FUN_09047c18");
int f090481d4(void *self, int a) __asm__("FUN_090481d4");
int f090481d4(void *self, int a)
{
    int r = 0;
    char **o = get090481d4(self, a);
    if (o)
        r = ((int (*)(char **, int))*(void **)(*o + 32))(o, a);
    return r;
}

char **get09048218(void *, int) __asm__("FUN_09047c18");
int f09048218(void *self, int a) __asm__("FUN_09048218");
int f09048218(void *self, int a)
{
    int r = 0;
    char **o = get09048218(self, a);
    if (o)
        r = ((int (*)(char **, int))*(void **)(*o + 28))(o, a);
    return r;
}
