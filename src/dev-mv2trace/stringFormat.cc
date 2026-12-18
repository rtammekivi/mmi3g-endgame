/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9S0804b2d86formatEPKcz=0x0804b2d8 _Z11contextInfoP9S0804b2d8=0x08045aac _ZN9S0804b2d8C1EPKc=0x0804b184 _ZN9S0804b2d86assignEPKcj=0x0804b0c4 */

extern "C" {
int getpid();
int pthread_self();
unsigned int strlen(const char *s);
}

extern char empty0804b2d8[] __asm__("d_080505cc");

struct S0804b2d8 {
    char *p;
    S0804b2d8() : p(empty0804b2d8) {}
    S0804b2d8(const S0804b2d8 &o);
    S0804b2d8(const char *s);
    void assign(const char *s, unsigned int n);
    void format(const char *fmt, ...);
};

int vformat0804b2d8(S0804b2d8 *s, char *buf, int n, const char *fmt, __builtin_va_list ap) __asm__("FUN_0804b1cc");
int level0804b2d8() __asm__("FUN_080463ac");

void S0804b2d8::format(const char *fmt, ...)
{
    __builtin_va_list ap;
    char buf[257];
    __builtin_va_start(ap, fmt);
    vformat0804b2d8(this, buf, sizeof buf, fmt, ap);
}

S0804b2d8 contextInfo(S0804b2d8 *pid)
{
    S0804b2d8 s;
    s.format("Context: %d TID: %d PID: %d", level0804b2d8(), pthread_self(), getpid());
    pid->format("PID%d", getpid());
    return s;
}

S0804b2d8::S0804b2d8(const char *s) : p(empty0804b2d8)
{
    if (s)
        assign(s, strlen(s));
}
