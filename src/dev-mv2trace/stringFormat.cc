/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9S0804b2d86formatEPKcz=0x0804b2d8 _Z11contextInfoP9S0804b2d8=0x08045aac _ZN9S0804b2d8C1EPKc=0x0804b184 _ZN9S0804b2d86assignEPKcj=0x0804b0c4 */

extern "C" {
int getpid();
int pthread_self();
unsigned int strlen(const char *s);
int vsnprintf(char *buf, unsigned int n, const char *fmt, __builtin_va_list ap);
void *memmove(void *d, const void *s, unsigned int n);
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
extern unsigned char utf8Len0804b1cc[] __asm__("d_080504cc");
void attach0804b1cc(S0804b2d8 *s, int copy, unsigned int n) __asm__("FUN_0804b018");

int vformat0804b2d8(S0804b2d8 *s, char *buf, int n, const char *fmt, __builtin_va_list ap)
{
    int trunc = 0;
    unsigned int len = vsnprintf(buf, n, fmt, ap);
    if (len > (unsigned int)n - 1) {
        trunc = 1;
        len = n - 1;
    }
    buf[n - 1] = 0;
    int chars = 0;
    int bytes = 0;
    const char *p = buf;
    while (bytes < (int)len) {
        unsigned char k = utf8Len0804b1cc[(unsigned char)*p++];
        unsigned int next = bytes + k;
        if (((next > len) | (k == 0xff)) != 0)
            break;
        if (k > 1) {
            unsigned char m = k - 1;
            while (m-- != 0) {
                if (*p >= 0)
                    break;
                p++;
            }
            if (++m != 0)
                break;
        }
        bytes = next;
        chars++;
    }
    attach0804b1cc(s, 1, bytes);
    int *h = (int *)s->p;
    memmove((char *)h + 17, buf, bytes + 1);
    ((int *)s->p)[3] = chars;
    ((int *)s->p)[2] = bytes;
    s->p[17 + ((int *)s->p)[2]] = 0;
    return trunc ^ 1;
}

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
