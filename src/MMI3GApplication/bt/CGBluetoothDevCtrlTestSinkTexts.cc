/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 memset=0x0804b7cc */
#include "CHBTrace.h"

extern "C" {
void *memset(void *p, int c, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
}

extern const char msgNotDefined[] __asm__("s_0993e3b8");

struct CSinkZero {
    int a;
    int b;
    int arr[10];
    char rest[84];
};

struct CSinkAddr {
    int a;
    int b;
    char addr[6];
    char rest[0x253];
};

struct CSinkBig {
    int a;
    int b;
    int c;
    char flag;
    char text[0x258];
    char pad[3];
};

struct CSinkText {
    int a;
    int b;
    int c;
    char text[0x259];
};

struct CSinkBlob {
    char m[56];
};

class CSinkIf {
public:
    virtual void s0(const CSinkZero &p, int id);
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6(const CSinkAddr &p, int id);
    virtual void s7(const CSinkBig &p, int id);
    virtual void s8(const CSinkBig &p, int id);
    virtual void s9(const CSinkBig &p, int id);
    virtual void s10(const CSinkBig &p, int id);
    virtual void s11(const CSinkBig &p, int id);
    virtual void s12(const CSinkBig &p, int id);
    virtual void s13(const CSinkText &p, int id);
    virtual void s14(const CSinkText &p, int id);
    virtual void s15(const CSinkText &p, int id);
    virtual void s16(const CSinkText &p, int id);
    virtual void s17(const CSinkText &p, int id);
    virtual void s18(const CSinkBlob &p, int id);
    virtual void s19(const CSinkText &p, int id);
    virtual void s20(const CSinkText &p, int id);
    virtual void s21(const void *p, int id);
};

struct CSinkSelf {
    int m_0;
    int m_4;
    CSinkIf *m_8;
};

extern const CSinkBlob defaultBlob __asm__("d_0993eb4c");

extern const CHBTraceInfo trace_09d77270 __asm__("d_09d77270");
void sink13(CSinkSelf *self) __asm__("FUN_08f8f124");
void sink13(CSinkSelf *self)
{
    CHBTrace trace(&trace_09d77270);
    trace.warning(msgNotDefined);
    const CSinkText p = { 0, 0, 0, "" };
    self->m_8->s13(p, 89);
}

extern const CHBTraceInfo trace_09d77264 __asm__("d_09d77264");
void sink14(CSinkSelf *self) __asm__("FUN_08f8f1b0");
void sink14(CSinkSelf *self)
{
    CHBTrace trace(&trace_09d77264);
    trace.warning(msgNotDefined);
    const CSinkText p = { 0, 0, 0, "" };
    self->m_8->s14(p, 89);
}

extern const CHBTraceInfo trace_09d77258 __asm__("d_09d77258");
void sink15(CSinkSelf *self) __asm__("FUN_08f8f23c");
void sink15(CSinkSelf *self)
{
    CHBTrace trace(&trace_09d77258);
    trace.warning(msgNotDefined);
    const CSinkText p = { 0, 0, 0, "" };
    self->m_8->s15(p, 89);
}

extern const CHBTraceInfo trace_09d7724c __asm__("d_09d7724c");
void sink16(CSinkSelf *self) __asm__("FUN_08f8f2c8");
void sink16(CSinkSelf *self)
{
    CHBTrace trace(&trace_09d7724c);
    trace.warning(msgNotDefined);
    const CSinkText p = { 0, 0, 0, "" };
    self->m_8->s16(p, 89);
}

extern const CHBTraceInfo trace_09d77240 __asm__("d_09d77240");
void sink17(CSinkSelf *self) __asm__("FUN_08f8f354");
void sink17(CSinkSelf *self)
{
    CHBTrace trace(&trace_09d77240);
    trace.warning(msgNotDefined);
    const CSinkText p = { 0, 0, 0, "" };
    self->m_8->s17(p, 89);
}

extern const CHBTraceInfo trace_09d77234 __asm__("d_09d77234");
void sink18(CSinkSelf *self) __asm__("FUN_08f8f3e0");
void sink18(CSinkSelf *self)
{
    CHBTrace trace(&trace_09d77234);
    trace.warning(msgNotDefined);
    CSinkBlob p = defaultBlob;
    self->m_8->s18(p, 89);
}

extern const CHBTraceInfo trace_09d77228 __asm__("d_09d77228");
void sink19(CSinkSelf *self) __asm__("FUN_08f8f44c");
void sink19(CSinkSelf *self)
{
    CHBTrace trace(&trace_09d77228);
    trace.warning(msgNotDefined);
    const CSinkText p = { 0, 0, 0, "" };
    self->m_8->s19(p, 89);
}

extern const CHBTraceInfo trace_09d7721c __asm__("d_09d7721c");
void sink20(CSinkSelf *self) __asm__("FUN_08f8f4d8");
void sink20(CSinkSelf *self)
{
    CHBTrace trace(&trace_09d7721c);
    trace.warning(msgNotDefined);
    const CSinkText p = { 0, 0, 0, "" };
    self->m_8->s20(p, 89);
}
