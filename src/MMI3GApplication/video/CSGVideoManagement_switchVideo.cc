/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceSwitchVideo __asm__("d_09cdbf44");
extern const int videoFocusSplitting __asm__("d_095d00b0");
extern const char msgRequestSwitchVideo[] __asm__("s_09513958");
extern const char msgSplittingDisabled[] __asm__("s_095139bc");

enum {
    SWITCH_NOT_AVAILABLE = 1,
    SWITCH_NOT_CONFIGURED
};

const char *switchModeName(const int &mode) __asm__("FUN_084297dc");

class CVideoManager {
public:
    void requestSwitchVideo(const unsigned char &source, const unsigned char &sink, const int &mode, const unsigned char &viewport, int request) __asm__("FUN_0842c118");
};

class CVideoManagementStub {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void responseSwitchVideo(const unsigned char &source, const unsigned char &sink, const int &result);
    const int &available() const { return m_available; }

private:
    int m_4[26];
    int m_available;
};

class CVideoStubBase {
public:
    virtual ~CVideoStubBase();

private:
    int m_4[4];
};

class CSGVideoManagement : public CVideoStubBase, public CVideoManagementStub {
public:
    void requestSwitchVideo(const unsigned char &source, const unsigned char &sink, const int &mode, const unsigned char &viewport, const int &request) __asm__("FUN_0842f35c");

private:
    int m_132[191];
    CVideoManager m_manager;
};

void CSGVideoManagement::requestSwitchVideo(const unsigned char &source, const unsigned char &sink, const int &mode, const unsigned char &viewport, const int &request)
{
    CHBTrace trace(&traceSwitchVideo);
    trace.info(msgRequestSwitchVideo, source, sink, switchModeName(mode), viewport, request);
    if (available()) {
        if (videoFocusSplitting) {
            m_manager.requestSwitchVideo(source, sink, mode, viewport, request);
        } else {
            trace.error(msgSplittingDisabled);
            responseSwitchVideo(source, sink, SWITCH_NOT_CONFIGURED);
        }
    } else {
        responseSwitchVideo(source, sink, SWITCH_NOT_AVAILABLE);
    }
}
