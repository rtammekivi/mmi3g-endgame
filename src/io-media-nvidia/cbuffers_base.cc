/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
void operator delete(void *p) throw();
void operator delete[](void *p) throw();

struct CBuffers;

struct CNvArray {
    char *p;
    CNvArray() : p(0) {}
    ~CNvArray()
    {
        if (p)
            delete[] p;
        p = 0;
    }
};

struct CNvQueueCallback {
    CNvQueueCallback(CBuffers *owner);
    virtual void key();
    virtual ~CNvQueueCallback() throw();
    CBuffers *owner;
};

struct CNvQueue {
    CNvQueue(CNvQueueCallback *cb, unsigned count);
    ~CNvQueue();
    char d[48];
};

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

struct CBuffers {
    CBuffers(unsigned count);
    virtual void key();
    virtual ~CBuffers();
    int Destroy();
    unsigned esize;
    unsigned count;
    CNvArray buf;
    CNvQueue q;
    CNvQueueCallback cb;
    CNvMutex mutex;
    CNvQueueCallback *client;
};

__asm__(".set _ZTV8CBuffers, 0x082b0b70 - 8");
__asm__(".set _ZN8CBuffers7DestroyEv, FUN_081064e0");
__asm__(".set _ZN16CNvQueueCallbackC1EP8CBuffers, FUN_081068e0");
__asm__(".set _ZN16CNvQueueCallbackD1Ev, FUN_081073a0");
__asm__(".set _ZN8CNvQueueC1EP16CNvQueueCallbackj, FUN_081076a0");
__asm__(".set _ZN8CNvQueueD1Ev, FUN_08107800");
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".global FUN_08105d00\n.set FUN_08105d00, _ZN8CBuffersC2Ej");
__asm__(".global FUN_08105e20\n.set FUN_08105e20, _ZN8CBuffersC1Ej");
__asm__(".global FUN_08105f40\n.set FUN_08105f40, _ZN8CBuffersD2Ev");
__asm__(".global FUN_081060a0\n.set FUN_081060a0, _ZN8CBuffersD1Ev");
__asm__(".global FUN_08106200\n.set FUN_08106200, _ZN8CBuffersD0Ev");

CBuffers::CBuffers(unsigned n) : esize(0), count(n), q(&cb, n), cb(this)
{
}

CBuffers::~CBuffers()
{
    Destroy();
}
