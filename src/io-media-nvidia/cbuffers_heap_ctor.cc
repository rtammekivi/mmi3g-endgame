/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

struct CBuffers {
    CBuffers(unsigned n);
    virtual ~CBuffers();
    char d[76];
};

struct CBuffersHeap : CBuffers {
    CBuffersHeap(int a, unsigned n, int b);
    virtual void key();
    int a;
    int b;
    CNvMutex mutex;
};

__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN8CBuffersC2Ej, FUN_08105d00");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZTV12CBuffersHeap, 0x082b0af0");
__asm__(".global FUN_08106cc0\n.set FUN_08106cc0, _ZN12CBuffersHeapC2Eiji");
__asm__(".global FUN_08106dc0\n.set FUN_08106dc0, _ZN12CBuffersHeapC1Eiji");

CBuffersHeap::CBuffersHeap(int a, unsigned n, int b) : CBuffers(n), a(a), b(b)
{
}
