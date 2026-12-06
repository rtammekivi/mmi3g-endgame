/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo9cd97a8 __asm__("d_09cd97a8");
extern const char text94e85e8[] __asm__("s_094e85e8");
extern const char text94e8600[] __asm__("s_094e8600");
extern const char text94e8614[] __asm__("s_094e8614");

class CSGBrowserImplEvent {
public:
    char m_0[20];
    char m_value[1];
};

int browserValue(void *p) __asm__("FUN_083a507c");

class CSGBrowserImpl {
public:
    void f08398864() __asm__("FUN_08398864");
    void f083988c4() __asm__("FUN_083988c4");
    void f08398924() __asm__("FUN_08398924");
    void f08398820(CSGBrowserImplEvent *ev) __asm__("FUN_08398820");
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56(const int &v) = 0;
};

void CSGBrowserImpl::f08398864()
{
    {
        CHBTrace trace(&traceInfo9cd97a8);
        trace.info(text94e85e8);
    }
    vf50();
}

void CSGBrowserImpl::f083988c4()
{
    {
        CHBTrace trace(&traceInfo9cd97a8);
        trace.info(text94e8600);
    }
    vf52();
}

void CSGBrowserImpl::f08398924()
{
    {
        CHBTrace trace(&traceInfo9cd97a8);
        trace.info(text94e8614);
    }
    vf49();
}

void CSGBrowserImpl::f08398820(CSGBrowserImplEvent *ev)
{
    int v = browserValue(ev->m_value);
    vf56(v);
}
