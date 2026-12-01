/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN13CNvBaseObjectD1Ev=FUN_0817fb20,_ZTv0_n28_N13CNvBaseObjectD1Ev,_ZN13CNvBaseObjectD0Ev=FUN_0817fc00,_ZTv0_n28_N13CNvBaseObjectD0Ev -lsda=FUN_0817fb20=d_0837ca2a,FUN_0817fc00=d_0837ca30 */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZTV13INvBaseObject, 0x082b820c");
__asm__(".set _ZTV13CNvBaseObject, 0x082b81cc");
__asm__(".set _ZN13CNvBaseObjectD1Ev, FUN_0817fb20");
__asm__(".set _ZN13CNvBaseObjectD0Ev, FUN_0817fc00");

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

struct INvBaseObject {
    virtual int v0() = 0;
    virtual int v1() = 0;
    virtual int v2() = 0;
    virtual int v3() = 0;
    virtual ~INvBaseObject() {}
};

struct CNvBaseObject : virtual INvBaseObject {
    CNvBaseObject() : refs(0) {}
    int v0() { return 0; }
    int v1() { return 0; }
    int v2() { return 0; }
    int v3() { return 0; }
    int x4;
    CNvMutex mutex;
    int refs;
};

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_base_object_dtor"))) void nv_base_object_dtor(void *p)
{
    new (p) CNvBaseObject;
}
