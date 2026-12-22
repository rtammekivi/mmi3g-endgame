/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo traceInit __asm__("d_09cfc35c");
extern const char sResponse[] __asm__("s_09653c9c");
extern const char sFailed[] __asm__("s_09653cb8");
extern const char sAlready[] __asm__("s_09653cdc");
extern const char sInitialized[] __asm__("s_09653cfc");
extern const char sBrowser[] __asm__("s_09653d14");
extern const char sUnknown[] __asm__("s_09653d1c");
extern const char sLayer[] __asm__("s_09653d3c");
extern int browserInitialized __asm__("d_09a3ba74");

struct CBrowserSettings {
    int set(const CHBString &name, const int &value) __asm__("FUN_08811700");
};
struct CBrowserTarget;
struct CBrowserLayer {
    void setPosition(CBrowserTarget *target, int layer, int x, int y) __asm__("FUN_08811a8c");
};
struct CBrowserFSM {
    void initDone(int *ok, void *context) __asm__("FUN_0881e248");
};
struct SLayerRect {
    int m_0[3];
    int x;
    int y;
};

class CBrowserPresCtrl {
public:
    void responseInitBrowser(const int &result) __asm__("FUN_08816408");
    SLayerRect &rect() { return m_rect; }

    char m_0[0xcc];
    CBrowserSettings m_settings;
    char m_cd[0x154 - 0xcd];
    CBrowserLayer m_layer;
    char m_155[0x1c8 - 0x155];
    CBrowserFSM m_fsm;
    char m_1c9[0x2a4 - 0x1c9];
    char m_target[0x43c - 0x2a4];
    SLayerRect m_rect;
    char m_450[0x4e4 - 0x450];
    char m_context[4];
};

void CBrowserPresCtrl::responseInitBrowser(const int &result)
{
    CHBTrace trace(&traceInit);
    trace.info(sResponse, result);
    switch (result) {
    case 2:
        trace.error(sFailed);
        browserInitialized = 0;
        break;
    case 1:
        trace.info(sAlready);
        browserInitialized = 1;
        break;
    case 0:
        trace.info(sInitialized);
        m_settings.set(CHBString(sBrowser), 0);
        browserInitialized = 1;
        break;
    default:
        trace.error(sUnknown, result);
        browserInitialized = 0;
        break;
    }
    if (browserInitialized) {
        trace.info(sLayer, rect().x, rect().y);
        m_layer.setPosition((CBrowserTarget *)m_target, 0, rect().x, rect().y);
    }
    m_fsm.initDone(&browserInitialized, m_context);
}
