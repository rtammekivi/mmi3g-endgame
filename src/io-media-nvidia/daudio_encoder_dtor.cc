/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__("_ZTV13DAudioEncoder = 0x082a02c4");
__asm__(".set _ZN15INvmEncodeAudio9ICallbackD2Ev, FUN_0804f89c");
__asm__(".set _ZN5NvPtrD1Ev, FUN_0804f6ec");

struct NvPtr {
    char c[4];
    ~NvPtr();
};

struct INvmEncodeAudio {
    struct ICallback {
        virtual void f();
        ~ICallback() throw();
    };
};

struct graph_ref;

struct DAudioEncoder : private INvmEncodeAudio::ICallback {
    int fd;
    graph_ref *gr;
    NvPtr codec;
    virtual ~DAudioEncoder() {}
};

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

template <int> struct Use {
    static void g(void *p)
    {
        new (p) DAudioEncoder;
    }
};

template struct Use<0>;
