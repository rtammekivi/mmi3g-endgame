/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c atexit=0x0804bfac _ZN9P0890748cC1Ev=0x0835cd10 _ZN9P0890748cD1Ev=0x0835cd58 _ZGVZ9f0890748cPvPcE1s=0x09d037b4 _ZZ9f0890748cPvPcE1s=0x09d037bc __tcf_0=0x08905bc0 _ZN9P08909204C1Ev=0x0835cd10 _ZN9P08909204D1Ev=0x0835cd58 _ZGVZ9f08909204PvPcE1s=0x09d038bc _ZZ9f08909204PvPcE1s=0x09d038c4 __tcf_1=0x08908120 _ZN9P0890b8c0C1Ev=0x0835cd10 _ZN9P0890b8c0D1Ev=0x0835cd58 _ZGVZ9f0890b8c0PvPcE1s=0x09d039c4 _ZZ9f0890b8c0PvPcE1s=0x09d039cc __tcf_2=0x08909dac _ZN9P08916a34C1Ev=0x0835cd10 _ZN9P08916a34D1Ev=0x0835cd58 _ZGVZ9f08916a34PvPcE1s=0x09d03c44 _ZZ9f08916a34PvPcE1s=0x09d03d74 __tcf_3=0x0890e208 _ZN9P08919330C1Ev=0x0835cd10 _ZN9P08919330D1Ev=0x0835cd58 _ZGVZ9f08919330PvPcE1s=0x09d03e74 _ZZ9f08919330PvPcE1s=0x09d03e7c __tcf_4=0x089181b4 */
#include "CHBTrace.h"

extern int g_09a50338 __asm__("d_09a50338");
extern int g_09a50334 __asm__("d_09a50334");

extern const CHBTraceInfo trace0890748c __asm__("d_09d03718");
extern const char m1_0890748c[] __asm__("s_096bf788");
extern const char m2_0890748c[] __asm__("s_096bf790");
struct P0890748c {
    P0890748c();
    ~P0890748c();
    void reset(int i, const bool &v) __asm__("FUN_0837d72c");
    int m_0;
    int m_1;
};
void handle0890748c(void *self, char *p, int level) __asm__("FUN_08905dfc");
void done0890748c(void *self) __asm__("FUN_08907260");

void f0890748c(void *self, char *p) __asm__("FUN_0890748c");
void f0890748c(void *self, char *p)
{
    CHBTrace trace(&trace0890748c);
    static P0890748c s;
    s.reset(0, false);
    unsigned short *code = (unsigned short *)(p + 26);
    if (*code == 0xd0d) {
        trace.info(m1_0890748c);
        handle0890748c(self, p, 0);
        done0890748c(self);
    } else if (trace.isEnabled(64)) {
        trace.debug(m2_0890748c, *code);
    }
}

extern const CHBTraceInfo trace08909204 __asm__("d_09d03820");
extern const char m1_08909204[] __asm__("s_096c07f8");
extern const char m2_08909204[] __asm__("s_096c0800");
struct P08909204 {
    P08909204();
    ~P08909204();
    void reset(int i, const bool &v) __asm__("FUN_0837d72c");
    int m_0;
    int m_1;
};
void handle08909204(void *self, char *p, int level) __asm__("FUN_08908304");
void done08909204(void *self) __asm__("FUN_08908fe0");

void f08909204(void *self, char *p) __asm__("FUN_08909204");
void f08909204(void *self, char *p)
{
    CHBTrace trace(&trace08909204);
    static P08909204 s;
    s.reset(0, false);
    unsigned short *code = (unsigned short *)(p + 26);
    if (*code == 0xd0f) {
        trace.info(m1_08909204);
        handle08909204(self, p, 0);
        done08909204(self);
    } else if (trace.isEnabled(64)) {
        trace.debug(m2_08909204, *code);
    }
}

extern const CHBTraceInfo trace0890b8c0 __asm__("d_09d03928");
extern const char m1_0890b8c0[] __asm__("s_096c2748");
extern const char m2_0890b8c0[] __asm__("s_096c2768");
struct P0890b8c0 {
    P0890b8c0();
    ~P0890b8c0();
    void reset(int i, const bool &v) __asm__("FUN_0837d72c");
    int m_0;
    int m_1;
};
void handle0890b8c0(void *self, char *p, int level) __asm__("FUN_0890a024");
void done0890b8c0(void *self) __asm__("FUN_0890b37c");

void f0890b8c0(void *self, char *p) __asm__("FUN_0890b8c0");
void f0890b8c0(void *self, char *p)
{
    CHBTrace trace(&trace0890b8c0);
    static P0890b8c0 s;
    s.reset(0, false);
    unsigned short *code = (unsigned short *)(p + 26);
    if (*code == 0xd0e) {
        trace.info(m1_0890b8c0);
        handle0890b8c0(self, p, 0);
        done0890b8c0(self);
    } else if (trace.isEnabled(64)) {
        trace.debug(m2_0890b8c0, *code);
    }
}

extern const CHBTraceInfo trace08916a34 __asm__("d_09d03b38");
extern const char m1_08916a34[] __asm__("s_096c832c");
extern const char m2_08916a34[] __asm__("s_096c8340");
struct P08916a34 {
    P08916a34();
    ~P08916a34();
    void reset(int i, const bool &v) __asm__("FUN_0837d72c");
    int m_0;
    int m_1;
};
void handle08916a34(void *self, char *p, int level) __asm__("FUN_089157b4");
void done08916a34(void *self) __asm__("FUN_08911f70");

void f08916a34(void *self, char *p) __asm__("FUN_08916a34");
void f08916a34(void *self, char *p)
{
    CHBTrace trace(&trace08916a34);
    static P08916a34 s;
    s.reset(0, false);
    unsigned short *code = (unsigned short *)(p + 26);
    if (*code == 0xd08) {
        trace.info(m1_08916a34);
        handle08916a34(self, p, 0);
        done08916a34(self);
    } else if (trace.isEnabled(64)) {
        trace.debug(m2_08916a34, *code);
    }
}

extern const CHBTraceInfo trace08919330 __asm__("d_09d03da8");
extern const char m1_08919330[] __asm__("s_096c9db8");
extern const char m2_08919330[] __asm__("s_096c9dc8");
struct P08919330 {
    P08919330();
    ~P08919330();
    void reset(int i, const bool &v) __asm__("FUN_0837d72c");
    int m_0;
    int m_1;
};
void handle08919330(void *self, char *p, int level) __asm__("FUN_08918568");
void done08919330(void *self) __asm__("FUN_089190e4");

void f08919330(void *self, char *p) __asm__("FUN_08919330");
void f08919330(void *self, char *p)
{
    CHBTrace trace(&trace08919330);
    static P08919330 s;
    s.reset(0, false);
    unsigned short code = *(unsigned short *)(p + 26);
    if (code == 0xd04) {
        trace.info(m1_08919330, g_09a50338);
        handle08919330(self, p, 0);
        done08919330(self);
    } else {
        trace.warning(m2_08919330, g_09a50338, g_09a50334, code);
    }
}
