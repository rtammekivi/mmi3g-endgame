/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Pin {
    char pad[28];
    char *m28;
};
int conv086ce778(void *p) __asm__("FUN_08609d1c");
int k1086ce778(void *p, int v) __asm__("FUN_086cdbbc");
int k2086ce778(void *p) __asm__("FUN_08762bcc");
int kdone086ce778(void *p) __asm__("FUN_08c6d43a");
struct P086ce778 {
    char pad[64];
    Pin in;
    int a(void *s) __asm__("FUN_086ce778");
};
int P086ce778::a(void *s)
{
    if (!k1086ce778(in.m28 + 1156, conv086ce778(s)))
        return 0;
    if (!k2086ce778(in.m28 + 1156))
        return 0;
    bool t;
    if (kdone086ce778(in.m28 + 1156))
        t = 1;
    else
        t = 0;
    return t;
}
