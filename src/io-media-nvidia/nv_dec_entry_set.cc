/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct gh_Src {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual int find(int a, int b);
};

struct gh_Slot {
    void set(int v) __asm__("FUN_081fe060");
};

struct gh_Owner {
    virtual void f0();
    virtual void f1();
    virtual gh_Src *src();
    int x4;
    gh_Slot slot;
    void select(int a) throw(int) __asm__("FUN_081fdec0");
};

void gh_Owner::select(int a) throw(int)
{
    slot.set(src()->find(a, 0));
}
