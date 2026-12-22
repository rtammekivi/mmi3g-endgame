/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo requestInfo __asm__("d_09cf6778");
extern const char requestText[] __asm__("d_095daa4c");
extern const char sourceText[] __asm__("d_095daa64");
extern const char formatText[] __asm__("d_095daa78");
extern const char mediaText[] __asm__("d_095daa8c");
extern const char lengthText[] __asm__("d_095daaa0");
extern const char frameText[] __asm__("d_095daab4");

struct MOSTParams {
    unsigned char m_source;
    unsigned char m_format;
    unsigned char m_media;
    unsigned short m_length;
    unsigned short m_frameSize;
};

class CMmeDevBase {
public:
    virtual ~CMmeDevBase();

private:
    int m_4[90];
};

class CMOSTParamsLoader {
public:
    virtual ~CMOSTParamsLoader();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void paramsLoaded();
};

class CMmeDevImpl : public CMmeDevBase, public CMOSTParamsLoader {
public:
    void requestLoadMOSTParams(const MOSTParams &params) __asm__("FUN_0873a2e4");
};

void CMmeDevImpl::requestLoadMOSTParams(const MOSTParams &params)
{
    CHBTrace trace(&requestInfo);
    trace.info(requestText);
    trace.info(sourceText, params.m_source);
    trace.info(formatText, params.m_format);
    trace.info(mediaText, params.m_media);
    trace.info(lengthText, params.m_length);
    trace.info(frameText, params.m_frameSize);
    paramsLoaded();
}
