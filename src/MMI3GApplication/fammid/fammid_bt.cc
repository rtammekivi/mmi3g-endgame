/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E082bec3c {
    char m[1796];
    E082bec3c &operator=(const E082bec3c &o) __asm__("FUN_082ab914");
};
struct X082bec3c {
    int h;
    E082bec3c e[8];
    X082bec3c &operator=(const X082bec3c &o) __asm__("FUN_082bec3c");
};
X082bec3c &X082bec3c::operator=(const X082bec3c &o)
{
    if (this != &o)
        for (unsigned i = 0; i < 8; i++)
            e[i] = o.e[i];
    return *this;
}

struct E082ef2f0 {
    char m[148];
    E082ef2f0 &operator=(const E082ef2f0 &o) __asm__("FUN_082e8a38");
};
struct X082ef2f0 {
    int h;
    E082ef2f0 e[16];
    X082ef2f0 &operator=(const X082ef2f0 &o) __asm__("FUN_082ef2f0");
};
X082ef2f0 &X082ef2f0::operator=(const X082ef2f0 &o)
{
    if (this != &o)
        for (unsigned i = 0; i < 16; i++)
            e[i] = o.e[i];
    return *this;
}
