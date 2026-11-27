/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>
struct FrSlEntry {
    int x0;
    int x4;
    int x8;
    int value;
};

struct FrSlTarget {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int Seek(int a, int b, int c);
};

struct FrSl {
    int x0;
    int x4;
    std::vector<FrSlEntry> entries;
    FrSlTarget *target;
    int x24;
    int index;
};

int fr_sl_current(FrSl *l, int *out) __asm__("FUN_0819fc00");
int fr_sl_current(FrSl *l, int *out)
{
    *out = l->entries[l->index].value;
    return 0;
}

int fr_sl_seek(FrSl *l, int a, int b, int c) __asm__("FUN_0819fc20");
int fr_sl_seek(FrSl *l, int a, int b, int c)
{
    FrSlTarget *t = l->target;
    if (t)
        return t->Seek(a, b, c);
    return 0x8000000a;
}
