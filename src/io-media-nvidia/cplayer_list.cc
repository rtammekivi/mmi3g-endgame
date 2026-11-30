/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZN11CPlayerListC1Ev=FUN_08063040,_ZN11CPlayerListD1Ev=FUN_080631bc -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__(".set _ZN7NvAllocC1Ev, FUN_08063550");
__asm__(".set _ZN7NvAllocD1Ev, FUN_0806355a");
__asm__(".set _ZN5NvVecC1ERK7NvAlloc, FUN_08063564");
__asm__(".set _ZN5NvVecD1Ev, FUN_080635c4");

struct NvAlloc {
    NvAlloc() throw();
    ~NvAlloc() throw();
    char c;
};

struct NvVec {
    NvVec(const NvAlloc &a = NvAlloc());
    ~NvVec();
    int d[3];
};

struct CPlayerList {
    int a;
    int b;
    NvVec v8;
    NvVec v20;
    char rest[36];
};

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

template <int> struct Use {
    static void g(void *p)
    {
        new (p) CPlayerList;
        ((CPlayerList *)p)->~CPlayerList();
    }
};

template struct Use<0>;
