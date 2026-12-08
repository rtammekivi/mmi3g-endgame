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

void lock088e6f90(const void *) __asm__("FUN_0807c6b4");
void unlock088e6f90(const void *) __asm__("FUN_0807c6cc");
struct Lk088e6f90 {
    const void *m;
    Lk088e6f90(const void *m_) : m(m_) { lock088e6f90(m_); }
    ~Lk088e6f90() { unlock088e6f90(m); }
};
struct T088e6f90;
extern const CHBTraceInfo i088e6f90 __asm__("d_09d02388");
extern int g088e6f90 __asm__("d_09a502e8");
extern char mtx088e6f90 __asm__("d_09d02344");
int alloc088e6f90(int) __asm__("FUN_0807e738");
void ctor088e6f90(int) __asm__("FUN_088e6ea8");
void cl088e6f90() __asm__("FUN_088e70bc");
int reg088e6f90(void (*)()) __asm__("FUN_0804bfac");
int f088e6f90() __asm__("FUN_088e6f90");
int f088e6f90()
{
    CHBTrace trace(&i088e6f90);
    Lk088e6f90 lk(&mtx088e6f90);
    if (!g088e6f90) {
        int p = alloc088e6f90(88);
        if (p)
            ctor088e6f90(p);
        g088e6f90 = p;
        reg088e6f90(cl088e6f90);
    }
    return g088e6f90;
}

void lock088e85e4(const void *) __asm__("FUN_0807c6b4");
void unlock088e85e4(const void *) __asm__("FUN_0807c6cc");
struct Lk088e85e4 {
    const void *m;
    Lk088e85e4(const void *m_) : m(m_) { lock088e85e4(m_); }
    ~Lk088e85e4() { unlock088e85e4(m); }
};
struct T088e85e4;
extern const CHBTraceInfo i088e85e4 __asm__("d_09d02478");
extern int g088e85e4 __asm__("d_09a502f4");
extern char mtx088e85e4 __asm__("d_09d02434");
int alloc088e85e4(int) __asm__("FUN_0807e738");
void ctor088e85e4(int) __asm__("FUN_088e8588");
void cl088e85e4() __asm__("FUN_088e8208");
int reg088e85e4(void (*)()) __asm__("FUN_0804bfac");
int f088e85e4() __asm__("FUN_088e85e4");
int f088e85e4()
{
    CHBTrace trace(&i088e85e4);
    Lk088e85e4 lk(&mtx088e85e4);
    if (!g088e85e4) {
        int p = alloc088e85e4(116);
        if (p)
            ctor088e85e4(p);
        g088e85e4 = p;
        reg088e85e4(cl088e85e4);
    }
    return g088e85e4;
}

void lock088e8bcc(const void *) __asm__("FUN_0807c6b4");
void unlock088e8bcc(const void *) __asm__("FUN_0807c6cc");
struct Lk088e8bcc {
    const void *m;
    Lk088e8bcc(const void *m_) : m(m_) { lock088e8bcc(m_); }
    ~Lk088e8bcc() { unlock088e8bcc(m); }
};
struct T088e8bcc;
extern const CHBTraceInfo i088e8bcc __asm__("d_09d024bc");
extern int g088e8bcc __asm__("d_09a502f8");
extern char mtx088e8bcc __asm__("d_09d02484");
int alloc088e8bcc(int) __asm__("FUN_0807e738");
void ctor088e8bcc(int) __asm__("FUN_088e8b88");
void cl088e8bcc() __asm__("FUN_088e8998");
int reg088e8bcc(void (*)()) __asm__("FUN_0804bfac");
int f088e8bcc() __asm__("FUN_088e8bcc");
int f088e8bcc()
{
    CHBTrace trace(&i088e8bcc);
    Lk088e8bcc lk(&mtx088e8bcc);
    if (!g088e8bcc) {
        int p = alloc088e8bcc(96);
        if (p)
            ctor088e8bcc(p);
        g088e8bcc = p;
        reg088e8bcc(cl088e8bcc);
    }
    return g088e8bcc;
}

void lock088e90f0(const void *) __asm__("FUN_0807c6b4");
void unlock088e90f0(const void *) __asm__("FUN_0807c6cc");
struct Lk088e90f0 {
    const void *m;
    Lk088e90f0(const void *m_) : m(m_) { lock088e90f0(m_); }
    ~Lk088e90f0() { unlock088e90f0(m); }
};
struct T088e90f0;
extern const CHBTraceInfo i088e90f0 __asm__("d_09d02500");
extern int g088e90f0 __asm__("d_09a502fc");
extern char mtx088e90f0 __asm__("d_09d024c8");
int alloc088e90f0(int) __asm__("FUN_0807e738");
void ctor088e90f0(int) __asm__("FUN_088e90ac");
void cl088e90f0() __asm__("FUN_088e8e58");
int reg088e90f0(void (*)()) __asm__("FUN_0804bfac");
int f088e90f0() __asm__("FUN_088e90f0");
int f088e90f0()
{
    CHBTrace trace(&i088e90f0);
    Lk088e90f0 lk(&mtx088e90f0);
    if (!g088e90f0) {
        int p = alloc088e90f0(96);
        if (p)
            ctor088e90f0(p);
        g088e90f0 = p;
        reg088e90f0(cl088e90f0);
    }
    return g088e90f0;
}

void lock088e9844(const void *) __asm__("FUN_0807c6b4");
void unlock088e9844(const void *) __asm__("FUN_0807c6cc");
struct Lk088e9844 {
    const void *m;
    Lk088e9844(const void *m_) : m(m_) { lock088e9844(m_); }
    ~Lk088e9844() { unlock088e9844(m); }
};
struct T088e9844;
extern const CHBTraceInfo i088e9844 __asm__("d_09d02550");
extern int g088e9844 __asm__("d_09a50300");
extern char mtx088e9844 __asm__("d_09d0250c");
int alloc088e9844(int) __asm__("FUN_0807e738");
void ctor088e9844(int) __asm__("FUN_088e97e8");
void cl088e9844() __asm__("FUN_088e93c0");
int reg088e9844(void (*)()) __asm__("FUN_0804bfac");
int f088e9844() __asm__("FUN_088e9844");
int f088e9844()
{
    CHBTrace trace(&i088e9844);
    Lk088e9844 lk(&mtx088e9844);
    if (!g088e9844) {
        int p = alloc088e9844(116);
        if (p)
            ctor088e9844(p);
        g088e9844 = p;
        reg088e9844(cl088e9844);
    }
    return g088e9844;
}

void lock088e9e4c(const void *) __asm__("FUN_0807c6b4");
void unlock088e9e4c(const void *) __asm__("FUN_0807c6cc");
struct Lk088e9e4c {
    const void *m;
    Lk088e9e4c(const void *m_) : m(m_) { lock088e9e4c(m_); }
    ~Lk088e9e4c() { unlock088e9e4c(m); }
};
struct T088e9e4c;
extern const CHBTraceInfo i088e9e4c __asm__("d_09d02594");
extern int g088e9e4c __asm__("d_09a50304");
extern char mtx088e9e4c __asm__("d_09d0255c");
int alloc088e9e4c(int) __asm__("FUN_0807e738");
void ctor088e9e4c(int) __asm__("FUN_088e9e08");
void cl088e9e4c() __asm__("FUN_088e9ed8");
int reg088e9e4c(void (*)()) __asm__("FUN_0804bfac");
int f088e9e4c() __asm__("FUN_088e9e4c");
int f088e9e4c()
{
    CHBTrace trace(&i088e9e4c);
    Lk088e9e4c lk(&mtx088e9e4c);
    if (!g088e9e4c) {
        int p = alloc088e9e4c(100);
        if (p)
            ctor088e9e4c(p);
        g088e9e4c = p;
        reg088e9e4c(cl088e9e4c);
    }
    return g088e9e4c;
}

void lock088ea4f4(const void *) __asm__("FUN_0807c6b4");
void unlock088ea4f4(const void *) __asm__("FUN_0807c6cc");
struct Lk088ea4f4 {
    const void *m;
    Lk088ea4f4(const void *m_) : m(m_) { lock088ea4f4(m_); }
    ~Lk088ea4f4() { unlock088ea4f4(m); }
};
struct T088ea4f4;
extern const CHBTraceInfo i088ea4f4 __asm__("d_09d025d8");
extern int g088ea4f4 __asm__("d_09a50308");
extern char mtx088ea4f4 __asm__("d_09d025a0");
int alloc088ea4f4(int) __asm__("FUN_0807e738");
void ctor088ea4f4(int) __asm__("FUN_088ea4b0");
void cl088ea4f4() __asm__("FUN_088ea25c");
int reg088ea4f4(void (*)()) __asm__("FUN_0804bfac");
int f088ea4f4() __asm__("FUN_088ea4f4");
int f088ea4f4()
{
    CHBTrace trace(&i088ea4f4);
    Lk088ea4f4 lk(&mtx088ea4f4);
    if (!g088ea4f4) {
        int p = alloc088ea4f4(96);
        if (p)
            ctor088ea4f4(p);
        g088ea4f4 = p;
        reg088ea4f4(cl088ea4f4);
    }
    return g088ea4f4;
}

void lock088eb584(const void *) __asm__("FUN_0807c6b4");
void unlock088eb584(const void *) __asm__("FUN_0807c6cc");
struct Lk088eb584 {
    const void *m;
    Lk088eb584(const void *m_) : m(m_) { lock088eb584(m_); }
    ~Lk088eb584() { unlock088eb584(m); }
};
struct T088eb584;
extern const CHBTraceInfo i088eb584 __asm__("d_09d02690");
extern int g088eb584 __asm__("d_09a50310");
extern char mtx088eb584 __asm__("d_09d02640");
int alloc088eb584(int) __asm__("FUN_0807e738");
void ctor088eb584(int) __asm__("FUN_088eb528");
void cl088eb584() __asm__("FUN_088eb000");
int reg088eb584(void (*)()) __asm__("FUN_0804bfac");
int f088eb584() __asm__("FUN_088eb584");
int f088eb584()
{
    CHBTrace trace(&i088eb584);
    Lk088eb584 lk(&mtx088eb584);
    if (!g088eb584) {
        int p = alloc088eb584(116);
        if (p)
            ctor088eb584(p);
        g088eb584 = p;
        reg088eb584(cl088eb584);
    }
    return g088eb584;
}
