/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo traceVideoManagement __asm__("d_09cdbf20");
extern const char msgChangeBrightness[] __asm__("s_09513bd4");
extern const char msgChangeContrast[] __asm__("s_09513c10");
extern const char msgChangeColor[] __asm__("s_09513c4c");
extern const char msgChangeTint[] __asm__("s_09513c84");
extern const char msgSetBrightness[] __asm__("s_09513cbc");
extern const char msgSetContrast[] __asm__("s_09513cf8");
extern const char msgSetTint[] __asm__("s_09513d30");
extern const char msgNoStringVideoStandard[] __asm__("s_09513d64");
extern const char msgStdPal[] __asm__("s_09513d88");
extern const char msgStdNtsc[] __asm__("s_09513d94");
extern const char msgSetVideoStandard[] __asm__("s_09513da0");
extern const char msgNoStringDeInterlacing[] __asm__("s_09513ddc");
extern const char msgDiBob[] __asm__("s_09513e00");
extern const char msgDiWeave[] __asm__("s_09513e08");
extern const char msgDiOddOnly[] __asm__("s_09513e14");
extern const char msgSetDeInterlacing[] __asm__("s_09513e20");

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
    void changeFeature(const unsigned char &src, const unsigned char &sink, const int &feature, const short &value) __asm__("FUN_0842b838");
    void setFeature(const unsigned char &src, const unsigned char &sink, const int &feature, const char &value) __asm__("FUN_0842b6f8");
    void setVideoStandard(const unsigned char &src, const unsigned char &sink, const int &standard) __asm__("FUN_0842b5ac");
    void setDeInterlacing(const unsigned char &src, const unsigned char &sink, const int &mode) __asm__("FUN_0842b448");
};

class CVideoStubBase {
public:
    virtual ~CVideoStubBase();
private:
    int m_4[4];
};

class CSGVideoManagement : public CVideoStubBase, public CVideoProvider {
public:
    void requestChangeBrightness(const unsigned char &src, const unsigned char &sink, const short &value) __asm__("FUN_0842f9a8");
    void requestChangeContrast(const unsigned char &src, const unsigned char &sink, const short &value) __asm__("FUN_0842fa60");
    void requestChangeColor(const unsigned char &src, const unsigned char &sink, const short &value) __asm__("FUN_0842fb18");
    void requestChangeTint(const unsigned char &src, const unsigned char &sink, const short &value) __asm__("FUN_0842fbd0");
    void requestSetBrightness(const unsigned char &src, const unsigned char &sink, const char &value) __asm__("FUN_0842fc88");
    void requestSetContrast(const unsigned char &src, const unsigned char &sink, const char &value) __asm__("FUN_0842fd40");
    void requestSetColor(const unsigned char &src, const unsigned char &sink, const char &value) __asm__("FUN_0842fdf8");
    void requestSetTint(const unsigned char &src, const unsigned char &sink, const char &value) __asm__("FUN_0842feb0");
    void requestSetVideoStandard(const unsigned char &src, const unsigned char &sink, const int &standard) __asm__("FUN_0842ff68");
    void requestSetDeInterlacing(const unsigned char &src, const unsigned char &sink, const int &mode) __asm__("FUN_08430038");

private:
    char m_pad[764];
    CVideoManagerBase m_manager;
};

void CSGVideoManagement::requestChangeBrightness(const unsigned char &src, const unsigned char &sink, const short &value)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgChangeBrightness, src, sink, value);
    if (available())
        m_manager.changeFeature(src, sink, 0, value);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestChangeContrast(const unsigned char &src, const unsigned char &sink, const short &value)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgChangeContrast, src, sink, value);
    if (available())
        m_manager.changeFeature(src, sink, 1, value);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestChangeColor(const unsigned char &src, const unsigned char &sink, const short &value)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgChangeColor, src, sink, value);
    if (available())
        m_manager.changeFeature(src, sink, 2, value);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestChangeTint(const unsigned char &src, const unsigned char &sink, const short &value)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgChangeTint, src, sink, value);
    if (available())
        m_manager.changeFeature(src, sink, 3, value);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestSetBrightness(const unsigned char &src, const unsigned char &sink, const char &value)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgSetBrightness, src, sink, value);
    if (available())
        m_manager.setFeature(src, sink, 0, value);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestSetContrast(const unsigned char &src, const unsigned char &sink, const char &value)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgSetContrast, src, sink, value);
    if (available())
        m_manager.setFeature(src, sink, 1, value);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestSetColor(const unsigned char &src, const unsigned char &sink, const char &value)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgChangeColor, src, sink, value);
    if (available())
        m_manager.setFeature(src, sink, 2, value);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestSetTint(const unsigned char &src, const unsigned char &sink, const char &value)
{
    CHBTrace trace(&traceVideoManagement);
    trace.info(msgSetTint, src, sink, value);
    if (available())
        m_manager.setFeature(src, sink, 3, value);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestSetVideoStandard(const unsigned char &src, const unsigned char &sink, const int &standard)
{
    CHBTrace trace(&traceVideoManagement);
    const char *name = msgNoStringVideoStandard;
    switch (standard) {
    case 0:
        name = msgStdPal;
        break;
    case 1:
        name = msgStdNtsc;
        break;
    }
    trace.info(msgSetVideoStandard, src, sink, name);
    if (available())
        m_manager.setVideoStandard(src, sink, standard);
    else
        getFeature(src, sink, 2);
}

void CSGVideoManagement::requestSetDeInterlacing(const unsigned char &src, const unsigned char &sink, const int &mode)
{
    CHBTrace trace(&traceVideoManagement);
    const char *name = msgNoStringDeInterlacing;
    switch (mode) {
    case 0:
        name = msgDiBob;
        break;
    case 1:
        name = msgDiWeave;
        break;
    case 2:
        name = msgDiOddOnly;
        break;
    }
    trace.info(msgSetDeInterlacing, src, sink, name);
    if (available())
        m_manager.setDeInterlacing(src, sink, mode);
    else
        getFeature(src, sink, 2);
}
