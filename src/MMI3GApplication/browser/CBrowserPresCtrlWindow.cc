/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN20CBrowserWindowParamsC1Ev=0x08f66838 _ZN20CBrowserWindowParamsD1Ev=0x08f668f4 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCreateWindow __asm__("d_09cfc644");
extern const char msgCreateWindow[] __asm__("s_09652c5c");
extern const char msgRequestNewWindow[] __asm__("s_09652c74");

class CBrowserWindowParams {
public:
    CBrowserWindowParams();
    ~CBrowserWindowParams();

    int m_0[7];
    int m_visible;
    int m_scrollable;
    int m_36[7];
    int m_deleteImageContent;
    int m_layout;
};

class CBrowserProxy {
public:
    int requestNewWindow(const CHBString &url, int width, int height, int context, const CBrowserWindowParams &params)
        __asm__("FUN_0881184c");

private:
    int m_0[43];
};

class CBrowserActivation {
public:
    const char *name() const __asm__("FUN_0881f348");

private:
    int m_0[3];
};

class CBrowserPresCtrl {
public:
    CHBString startUrl() __asm__("FUN_08811ae0");
    void act_createWindow() __asm__("FUN_08812fd0");

private:
    int m_0[51];
    CBrowserProxy m_proxy;
    int m_376[75];
    int m_context;
    int m_680[44];
    int m_windowLayout;
    int m_progressiveRendering;
    int m_antiAlias;
    int m_deleteImageContent;
    int m_872[52];
    CBrowserActivation m_activation;
    int m_1092[5];
    int m_windowWidth;
    int m_windowHeight;
    int m_1120[33];
    int m_windowRequested;
};

void CBrowserPresCtrl::act_createWindow()
{
    CHBTrace trace(&traceCreateWindow);
    if (trace.isEnabled(64))
        trace.debug(msgCreateWindow, m_activation.name());
    m_windowRequested = 1;
    CBrowserWindowParams params;
    params.m_scrollable = 1;
    params.m_layout = m_windowLayout;
    params.m_visible = 1;
    params.m_deleteImageContent = m_deleteImageContent;
    if (trace.isEnabled(64))
        trace.debug(msgRequestNewWindow, startUrl().c_str(), m_windowWidth, m_windowHeight, m_context);
    m_proxy.requestNewWindow(startUrl(), m_windowWidth, m_windowHeight, m_context, params);
}
