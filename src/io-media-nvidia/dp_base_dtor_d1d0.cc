/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZN2B2D1Ev=FUN_08077d28,_ZN2B2D0Ev=FUN_08077d54 */
__asm__("_ZTV2B2 = d_082a0358 - 8");

struct B2 {
    virtual void f() {}
    virtual ~B2() {}
};

template <int> struct Use {
    static void g() { B2 b; }
};

template struct Use<0>;
