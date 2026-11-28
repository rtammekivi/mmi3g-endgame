/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN7FrWsDirD1Ev=FUN_0819a700,_ZN7FrWsDirD0Ev=FUN_0819a7c0 -lsda=FUN_0819a700=d_0837d16c,FUN_0819a7c0=d_0837d172 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZTV7FrWsDir=0x082b9548 _ZTV8FrWsBase=0x082b8984 _ZN8FrWsDirMD1Ev=0x0819b1a0 */
inline void *operator new(unsigned, void *p) throw() { return p; }

struct FrWsBase {
    virtual void key();
    virtual ~FrWsBase() {}
};

struct FrWsDirM {
    ~FrWsDirM();
    int x[6];
};

struct FrWsDir : FrWsBase {
    virtual void key2() {}
    FrWsDirM dir;
    void *sink;
    int active;
    FrWsDir() {}
};

template <class T> void _swd_root(void *p) { new (p) T(); }
template void _swd_root<FrWsDir>(void *p);

__asm__(".set _ZTV7FrWsDir, d_082b9545 + 3\n\t.set _ZTV8FrWsBase, d_082b8945 + 0x3f\n\t.set _ZN8FrWsDirMD1Ev, FUN_0819b1a0");
