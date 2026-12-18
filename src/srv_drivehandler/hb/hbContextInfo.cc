/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Z11contextInfoP9S0804b2d8=0x08055360 */

extern "C" {
int getpid();
int pthread_self();
}

extern char empty0804b2d8[] __asm__("d_0807f608");

struct S0804b2d8 {
    char *p;
    S0804b2d8() : p(empty0804b2d8) {}
    S0804b2d8(const S0804b2d8 &o);
    S0804b2d8(const char *s);
    void assign(const char *s, unsigned int n);
    void format(const char *fmt, ...) __asm__("FUN_080502b8");
};

int level0804b2d8() __asm__("FUN_08059818");

S0804b2d8 contextInfo(S0804b2d8 *pid)
{
    S0804b2d8 s;
    s.format("Context: %d TID: %d PID: %d", level0804b2d8(), pthread_self(), getpid());
    pid->format("PID%d", getpid());
    return s;
}
