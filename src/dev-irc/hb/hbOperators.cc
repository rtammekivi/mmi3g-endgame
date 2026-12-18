/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9S0804b2d8C1EPKc=0x08068150 _ZN9S0804b2d8D1Ev=0x08067e04 _ZN9S0804b2d86formatEPKcz=0x080682f4 _ZNK9S0804b2d86reportERKS_S1_=0x0806a724 _Znwj=0x0806a470 _ZnwjRKSt9nothrow_t=0x0806a484 _Znaj=0x0806a498 _ZnajRKSt9nothrow_t=0x0806a4ac _ZdlPv=0x0806a364 _ZdlPvRKSt9nothrow_t=0x0806a4c0 _ZdaPv=0x0806a4d4 _ZdaPvRKSt9nothrow_t=0x0806a4e8 */

namespace std {
struct nothrow_t {};
}

extern char empty080457a4[] __asm__("d_08074e50");

struct S0804b2d8 {
    char *p;
    S0804b2d8() : p(empty080457a4) {}
    S0804b2d8(const char *s);
    ~S0804b2d8();
    int format(const char *fmt, ...);
    void report(const S0804b2d8 &a, const S0804b2d8 &b) const;
};

void *alloc080457a4(unsigned int n) __asm__("FUN_0806a2ac");
void free080457a4(void *p) __asm__("FUN_0806a314");
void fatal080457a4(int code, const char *fmt, ...) __asm__("FUN_0806b144") __attribute__((noreturn));
void *newOrDie(unsigned int n) __asm__("FUN_0806a3c8");

void *newOrDie(unsigned int n)
{
    void *p = alloc080457a4(n);
    if ((p == 0) & (n != 0)) {
        {
            S0804b2d8 file("/dev/shmem");
            S0804b2d8 cls("ass");
            S0804b2d8 msg;
            msg.format("failed to allocate %u bytes", n);
            msg.report(file, cls);
        }
        fatal080457a4(0, "failed to allocate %u bytes", n);
    }
    return p;
}

void *operator new(unsigned int n)
{
    return newOrDie(n);
}

void *operator new(unsigned int n, const std::nothrow_t &) throw()
{
    return alloc080457a4(n);
}

void *operator new[](unsigned int n)
{
    return newOrDie(n);
}

void *operator new[](unsigned int n, const std::nothrow_t &) throw()
{
    return alloc080457a4(n);
}

void operator delete(void *p) throw()
{
    free080457a4(p);
}

void operator delete(void *p, const std::nothrow_t &) throw()
{
    free080457a4(p);
}

void operator delete[](void *p) throw()
{
    free080457a4(p);
}

void operator delete[](void *p, const std::nothrow_t &) throw()
{
    free080457a4(p);
}
