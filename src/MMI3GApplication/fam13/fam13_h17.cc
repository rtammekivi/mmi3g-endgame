/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
void *n0874aea0(int) __asm__("FUN_0807e738");
void c0874aea0(void *, unsigned short) __asm__("FUN_09036ab4");
void *f0874aea0(char *self, unsigned short a) __asm__("FUN_0874aea0");
void *f0874aea0(char *self, unsigned short a)
{
    unsigned short *q = (unsigned short *)(self + 64);
    if (*q != a)
        return 0;
    void *r = n0874aea0(28);
    if (r)
        c0874aea0(r, *q);
    return r;
}

void *n0874ae5c(int) __asm__("FUN_0807e738");
void c0874ae5c(void *, unsigned short) __asm__("FUN_09036c08");
void *f0874ae5c(char *self, unsigned short a) __asm__("FUN_0874ae5c");
void *f0874ae5c(char *self, unsigned short a)
{
    unsigned short *q = (unsigned short *)(self + 64);
    if (*q != a)
        return 0;
    void *r = n0874ae5c(12);
    if (r)
        c0874ae5c(r, *q);
    return r;
}
