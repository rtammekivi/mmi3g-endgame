/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo traceVideoManagement __asm__("d_09cdbf20");
extern const char msgGetBrightness[] __asm__("s_09513a50");
extern const char msgGetContrast[] __asm__("s_09513a88");
extern const char msgGetColor[] __asm__("s_09513abc");
extern const char msgGetTint[] __asm__("s_09513af0");
extern const char msgGetVideoStandard[] __asm__("s_09513b20");
extern const char msgGetVideoViewport[] __asm__("s_09513b5c");
extern const char msgGetVideoWatchdog[] __asm__("s_09513b98");

class CVideoProvider {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void getFeature(const unsigned char &src, const unsigned char &sink, const int &result);
    const int &available() const { return m_108; }

private:
    int m_4[26];
    int m_108;
};

class CVideoManagerBase {
public:
    void getFeature(const unsigned char &src, const unsigned char &sink, const int &result) __asm__("FUN_0842b944");
};

class CVideoStubBase {
public:
    virtual ~CVideoStubBase();
private:
    int m_4[4];
};

class CSGVideoManagement : public CVideoStubBase, public CVideoProvider {
public:
    void requestGetBrightness(const unsigned char &src, const unsigned char &sink) __asm__("FUN_0842f52c");
    void requestGetContrast(const unsigned char &src, const unsigned char &sink) __asm__("FUN_0842f5d0");
    void requestGetColor(const unsigned char &src, const unsigned char &sink) __asm__("FUN_0842f674");
    void requestGetTint(const unsigned char &src, const unsigned char &sink) __asm__("FUN_0842f718");
    void requestGetVideoStandard(const unsigned char &src, const unsigned char &sink) __asm__("FUN_0842f7bc");
    void requestGetVideoViewport(const unsigned char &src, const unsigned char &sink) __asm__("FUN_0842f860");
    void requestGetVideoWatchdog(const unsigned char &src, const unsigned char &sink) __asm__("FUN_0842f904");

private:
    char m_pad[764];
    CVideoManagerBase m_manager;
};

void CSGVideoManagement::requestGetBrightness(const unsigned char &src, const unsigned char &sink)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgGetBrightness, src, sink);
    if (available())
        m_manager.getFeature(src, sink, 0);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestGetContrast(const unsigned char &src, const unsigned char &sink)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgGetContrast, src, sink);
    if (available())
        m_manager.getFeature(src, sink, 1);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestGetColor(const unsigned char &src, const unsigned char &sink)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgGetColor, src, sink);
    if (available())
        m_manager.getFeature(src, sink, 2);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestGetTint(const unsigned char &src, const unsigned char &sink)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgGetTint, src, sink);
    if (available())
        m_manager.getFeature(src, sink, 3);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestGetVideoStandard(const unsigned char &src, const unsigned char &sink)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgGetVideoStandard, src, sink);
    if (available())
        m_manager.getFeature(src, sink, 4);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestGetVideoViewport(const unsigned char &src, const unsigned char &sink)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgGetVideoViewport, src, sink);
    if (available())
        m_manager.getFeature(src, sink, 5);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestGetVideoWatchdog(const unsigned char &src, const unsigned char &sink)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgGetVideoWatchdog, src, sink);
    if (available())
        m_manager.getFeature(src, sink, 8);
    else
        getFeature(src, sink, 2);
}
