/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN12CBuffersHeapD1Ev=FUN_08107480,_ZN12CBuffersHeapD0Ev=FUN_08107540 -lsda=FUN_08107480=d_0837c158,FUN_08107540=d_0837c15e */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZTV12CBuffersHeap, 0x082b0af0");

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

struct CBuffers {
    CBuffers(unsigned n);
    virtual ~CBuffers();
    virtual int Init(unsigned size) = 0;
    virtual int Destroy() = 0;
    char d[76];
};

struct CBuffersHeap : CBuffers {
    CBuffersHeap() : CBuffers(0) {}
    int Init(unsigned size) { return 0; }
    int Destroy() { return 0; }
    int a;
    int b;
    CNvMutex mutex;
};

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.cbuffers_heap_dtor"))) void cbuffers_heap_dtor(void *p)
{
    new (p) CBuffersHeap;
}
