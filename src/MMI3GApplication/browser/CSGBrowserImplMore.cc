/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CBrowserMsg48C1EiRK9CHBString=0x083a31dc _ZN13CBrowserMsg48nwEj=0x0807e738 _ZN13CBrowserMsg25nwEj=0x0807e738 _ZN13CBrowserMsg25C1EiRKiRK9CHBStringS1_=0x083a74c0 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceInfo9cd97a8 __asm__("d_09cd97a8");
extern const CHBTraceInfo traceInfo9cd97cc __asm__("d_09cd97cc");
extern const char text94e8a04[] __asm__("s_094e8a04");
extern const char text94e8998[] __asm__("s_094e8998");

int browserId(const void *p) __asm__("FUN_083a551e");
int browserKind(const void *p) __asm__("FUN_083a552e");

struct CBrowserPair {
    unsigned m_a;
    unsigned m_b;
};

struct CBrowserEvent {
    char m_0[20];
    CBrowserPair m_p;
};

struct CBrowserEventInt {
    char m_0[20];
    int m_a;
    int m_b;
};

struct CBrowserMsg48 {
    CBrowserMsg48(int a, const CHBString &s);
    void *operator new(unsigned size) throw();
    char m_0[48];
};

struct CBrowserTriple {
    unsigned m_a;
    unsigned m_b;
    unsigned m_c;
};

struct CBrowserEvent3 {
    char m_0[20];
    CBrowserTriple m_t;
};

struct CBrowserMsg25 {
    CBrowserMsg25(int kind, const int &a, const CHBString &s, const int &c);
    void *operator new(unsigned size) throw();
    char m_0[24];
};

class CBrowserQueue {
public:
    void post(int a, void *msg) __asm__("FUN_083a8860");
};

CBrowserQueue *browserQueue(void *base) __asm__("FUN_0839b3e4");
CHBString browserString3(const void *p) __asm__("FUN_08397b90");
CHBString browserString(const void *p) __asm__("FUN_08397bd8");
CHBString browserString2(const void *p) __asm__("FUN_08397b6c");

class CSGBrowserImpl {
public:
    void call08399280(CBrowserEvent *ev) __asm__("FUN_08399280");
    void call083992b4(CBrowserEvent *ev) __asm__("FUN_083992b4");
    void call08399320(CBrowserEvent *ev) __asm__("FUN_08399320");
    void call083993f0(CBrowserMsg48 *msg) __asm__("FUN_083993f0");
    void call083994d8(CBrowserEventInt *ev) __asm__("FUN_083994d8");
    void call08398ff0(CBrowserEvent *ev) __asm__("FUN_08398ff0");
    void call0839b4f8(CBrowserEvent3 *ev) __asm__("FUN_0839b4f8");
    void handle08f693b8() __asm__("FUN_08f693b8");
    void handle08f69118(int id) __asm__("FUN_08f69118");
    virtual void vf0(const int &v) = 0;
    virtual void vf1(const int &v) = 0;
    virtual void vf2(const int &v) = 0;
    virtual void vf3(const int &v) = 0;
    virtual void vf4(const int &v) = 0;
    virtual void vf5(const int &v) = 0;
    virtual void vf6(const int &v) = 0;
    virtual void vf7(const int &v) = 0;
    virtual void vf8(const int &v) = 0;
    virtual void vf9(const int &v) = 0;
    virtual void vf10(const int &v) = 0;
    virtual void vf11(const int &v) = 0;
    virtual void vf12(const int &v) = 0;
    virtual void vf13(const int &v) = 0;
    virtual void vf14(const int &v) = 0;
    virtual void vf15(const int &v) = 0;
    virtual void vf16(const int &v) = 0;
    virtual void vf17(const int &v) = 0;
    virtual void vf18(const int &v) = 0;
    virtual void vf19(const int &v) = 0;
    virtual void vf20(const int &v) = 0;
    virtual void vf21(const int &v) = 0;
    virtual void vf22(const int &v) = 0;
    virtual void vf23(const int &v) = 0;
    virtual void vf24(const int &v) = 0;
    virtual void vf25(const int &v) = 0;
    virtual void vf26(const int &v) = 0;
    virtual void vf27(const int &v) = 0;
    virtual void vf28(const int &v) = 0;
    virtual void vf29(const int &v) = 0;
    virtual void vf30(const int &v) = 0;
    virtual void vf31(const int &v) = 0;
    virtual void vf32(const int &v) = 0;
    virtual void vf33(const int &v) = 0;
    virtual void vf34(const int &v) = 0;
    virtual void vf35(const int &v) = 0;
    virtual void vf36(const int &v) = 0;
    virtual void vf37(const int &v) = 0;
    virtual void vf38(const int &v) = 0;
    virtual void vf39(const int &v) = 0;
    virtual void vf40(const int &v) = 0;
    virtual void vf41(const int &v) = 0;
    virtual void vf42(const int &v) = 0;
    virtual void vf43(const int &v) = 0;
    virtual void vf44(const int &v) = 0;
    virtual void vf45(const int &v) = 0;
    virtual void vf46(const int &v) = 0;
    virtual void vf47(const int &v) = 0;
    virtual void vf48(const int &v) = 0;
    virtual void vf49(const int &v) = 0;
    virtual void vf50(const int &v) = 0;
    virtual void vf51(const int &v) = 0;
    virtual void vf52(const int &v) = 0;
    virtual void vf53(const int &v) = 0;
    virtual void vf54(const int &a, const int &b, const CHBString &s) = 0;
    virtual void vf55(const int &v) = 0;
    virtual void vf56(const int &v) = 0;
    virtual void vf57(const int &v) = 0;
    virtual void vf58(const int &v) = 0;
    virtual void vf59(const int &v) = 0;
    char m_pad[0x3cc - 4];
    char m_3cc[1];
};

void CSGBrowserImpl::call08399280(CBrowserEvent *ev)
{
    const int &v = ev->m_p.m_a;
    vf47(v);
}

void CSGBrowserImpl::call083992b4(CBrowserEvent *ev)
{
    CHBTrace trace(&traceInfo9cd97a8);
    trace.info(text94e8a04);
    const int &v = ev->m_p.m_a;
    vf59(v);
}

void CSGBrowserImpl::call08399320(CBrowserEvent *ev)
{
    const CBrowserPair &p = ev->m_p;
    const int &a = p.m_a;
    const int &b = p.m_b;
    CHBString name = browserString(&p);
    vf54(a, b, name);
}

void CSGBrowserImpl::call083994d8(CBrowserEventInt *ev)
{
    int a = ev->m_a;
    CBrowserMsg48 *msg;
    {
        CHBString name = browserString2(&ev->m_a);
        msg = new CBrowserMsg48(a, name);
    }
    call083993f0(msg);
}

void CSGBrowserImpl::call08398ff0(CBrowserEvent *ev)
{
    CHBTrace trace(&traceInfo9cd97cc);
    const CBrowserPair *p = &ev->m_p;
    trace.warning(text94e8998, browserId(p));
    if (browserKind(p) == 1)
        handle08f693b8();
    else
        handle08f69118(browserId(p));
}

void CSGBrowserImpl::call0839b4f8(CBrowserEvent3 *ev)
{
    const CBrowserTriple &t = ev->m_t;
    const int &a = t.m_a;
    CBrowserMsg25 *msg;
    {
        CHBString name = browserString3(&t);
        const int &c = t.m_c;
        msg = new CBrowserMsg25(25, a, name, c);
    }
    browserQueue(m_3cc)->post(0, msg);
}
