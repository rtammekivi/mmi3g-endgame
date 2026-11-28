/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZN2B1D2Ev=FUN_08077898,_ZN2B2C2Ev=FUN_080778c4,_ZN2B2D2Ev=FUN_080778d8 */
__asm__("_ZTV2B1 = d_082b2b70 - 8");
__asm__("_ZTV2B2 = d_082a0358 - 8");

struct B1 {
    virtual void key();
    virtual ~B1() {}
};

struct B2 {
    virtual void key();
    B2() {}
    virtual ~B2() {}
};

template <int> struct Root : B1, B2 {
    Root() {}
    ~Root() {}
};

template struct Root<0>;
