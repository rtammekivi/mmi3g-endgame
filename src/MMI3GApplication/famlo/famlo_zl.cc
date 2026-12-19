/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt082a6db4[] __asm__("d_094225d0");
void ctor082a6db4(char *p) __asm__("FUN_0828b128");
void init082a6db4(char *p, void *b) __asm__("FUN_0821eaa8");
void f082a6db4(char *p, void *b) __asm__("FUN_082a6db4");
void f082a6db4(char *p, void *b)
{
    *(char **)p = vt082a6db4;
    char *q = p + 4;
    for (int i = 19; i != -1; i--) {
        ctor082a6db4(q);
        q += 16;
    }
    init082a6db4(p, b);
}

extern char vt082a6e94[] __asm__("d_0945b7fc");
void ctor082a6e94(char *p) __asm__("FUN_08286f9c");
void init082a6e94(char *p, void *b) __asm__("FUN_0829da40");
void f082a6e94(char *p, void *b) __asm__("FUN_082a6e94");
void f082a6e94(char *p, void *b)
{
    *(char **)p = vt082a6e94;
    char *q = p + 4;
    for (int i = 15; i != -1; i--) {
        ctor082a6e94(q);
        q += 12;
    }
    init082a6e94(p, b);
}

extern char vt082e88e0[] __asm__("d_09466a64");
void ctor082e88e0(char *p) __asm__("FUN_082bc1c0");
void init082e88e0(char *p, void *b) __asm__("FUN_082e8894");
void f082e88e0(char *p, void *b) __asm__("FUN_082e88e0");
void f082e88e0(char *p, void *b)
{
    *(char **)p = vt082e88e0;
    char *q = p + 4;
    for (int i = 15; i != -1; i--) {
        ctor082e88e0(q);
        q += 8;
    }
    init082e88e0(p, b);
}
