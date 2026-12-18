/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9S0804b2d8C1EPKc=0x08050088 _ZN9S0804b2d8D1Ev=0x0804fd4c _ZN9S0804b2d86formatEPKcz=0x080502b8 _ZNK9S0804b2d86reportERKS_S1_=0x080553f4 */

extern char empty080457a4[] __asm__("d_0807f608");

struct S0804b2d8 {
    char *p;
    S0804b2d8() : p(empty080457a4) {}
    S0804b2d8(const char *s);
    ~S0804b2d8();
    int format(const char *fmt, ...);
    void report(const S0804b2d8 &a, const S0804b2d8 &b) const;
};

void *alloc080457a4(unsigned int n) __asm__("FUN_08054d14");
void fatal080457a4(int code, const char *fmt, ...) __asm__("FUN_08058c74") __attribute__((noreturn));
void *newOrDie(unsigned int n) __asm__("FUN_08054ff8");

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
