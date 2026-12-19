/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S082bffa4 {
    int h;
    unsigned char c[6];
    S082bffa4 &operator=(const S082bffa4 &o) __asm__("FUN_082bffa4");
};
S082bffa4 &S082bffa4::operator=(const S082bffa4 &o)
{
    if (this != &o)
        for (unsigned i = 0; i < 6; i++)
            c[i] = o.c[i];
    return *this;
}

struct S082ef804 {
    int h;
    unsigned char c[16];
    S082ef804 &operator=(const S082ef804 &o) __asm__("FUN_082ef804");
};
S082ef804 &S082ef804::operator=(const S082ef804 &o)
{
    if (this != &o)
        for (unsigned i = 0; i < 16; i++)
            c[i] = o.c[i];
    return *this;
}
