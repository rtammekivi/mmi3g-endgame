/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Sr {
    virtual int v0();
    virtual int v1();
    virtual int read(unsigned char *b);
};
struct T08698718 {
    int read(Sr *s) __asm__("FUN_08698718");
};
int T08698718::read(Sr *s)
{
    unsigned char b;
    if (!s->read(&b))
        return 0;
    if (b == 0)
        *(int *)((char *)this + 4) = b;
    else if (b == 1)
        *(int *)((char *)this + 4) = b;
    return 1;
}

struct T08698790 {
    int read(Sr *s) __asm__("FUN_08698790");
};
int T08698790::read(Sr *s)
{
    unsigned char b;
    if (!s->read(&b))
        return 0;
    if (b == 0)
        *(int *)((char *)this + 20) = b;
    else if (b == 1)
        *(int *)((char *)this + 20) = b;
    return 1;
}

struct T08698810 {
    int read(Sr *s) __asm__("FUN_08698810");
};
int T08698810::read(Sr *s)
{
    unsigned char b;
    if (!s->read(&b))
        return 0;
    if (b == 0)
        *(int *)((char *)this + 52) = b;
    else if (b == 1)
        *(int *)((char *)this + 52) = b;
    return 1;
}
