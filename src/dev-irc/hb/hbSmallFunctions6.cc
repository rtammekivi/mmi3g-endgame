/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN9V0805b324C1Eiii=0x0806bc90 _ZN9V0805b324C1ERKS_=0x0806bcaa */

struct V0805dda8 { unsigned count; };
const int &at0804b394(V0805dda8 *v, unsigned i) __asm__("FUN_08061ea0");
extern const int zero08077fd4 __asm__("d_080734dc");
int get0805dda8(V0805dda8 *v, unsigned i) __asm__("FUN_0806c9c4");
int get0805dda8(V0805dda8 *v, unsigned i)
{
    if (i < v->count)
        return at0804b394(v, i);
    return zero08077fd4;
}
struct V0805b324 {
    short major;
    short minor;
    short patch;
    V0805b324(int a, int b, int c);
    V0805b324(int a, int b);
    V0805b324(const V0805b324 &o);
};

V0805b324::V0805b324(int a, int b, int c)
{
    major = a;
    minor = b;
    patch = c;
}

V0805b324::V0805b324(int a, int b)
{
    major = a;
    minor = b;
    patch = 0;
}

V0805b324::V0805b324(const V0805b324 &o)
{
    major = o.major;
    minor = o.minor;
    patch = o.patch;
}
