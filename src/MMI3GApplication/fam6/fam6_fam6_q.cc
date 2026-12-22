/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:          _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
void lock088dd93c(const void *) __asm__("FUN_0807c6b4");
void unlock088dd93c(const void *) __asm__("FUN_0807c6cc");
struct Lk088dd93c {
    const void *m;
    Lk088dd93c(const void *m_) : m(m_) { lock088dd93c(m_); }
    ~Lk088dd93c() { unlock088dd93c(m); }
};
struct T088dd93c;
extern const CHBTraceInfo i088dd93c __asm__("d_09d01e50");
extern int g088dd93c __asm__("d_09a502dc");
extern char mtx088dd93c __asm__("d_09d01e0c");
int alloc088dd93c(int) __asm__("FUN_0807e738");
void ctor088dd93c(int) __asm__("FUN_088dd7e8");
void cl088dd93c() __asm__("FUN_088dd028");
int reg088dd93c(void (*)()) __asm__("FUN_0804bfac");
int f088dd93c() __asm__("FUN_088dd93c");
int f088dd93c()
{
    CHBTrace trace(&i088dd93c);
    Lk088dd93c lk(&mtx088dd93c);
    if (!g088dd93c) {
        int p = alloc088dd93c(64);
        if (p)
            ctor088dd93c(p);
        g088dd93c = p;
        reg088dd93c(cl088dd93c);
    }
    return g088dd93c;
}

