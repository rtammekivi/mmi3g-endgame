/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceBrowserView __asm__("d_09cfc4ac");
extern const char textBrowserView[] __asm__("s_0965311c");

void browserViewRefresh(void *view) __asm__("FUN_088212e0");

typedef void (*BrowserViewFn)(void *self, void *view);

class CBrowserPresCtrlView {
public:
    void refreshView() __asm__("FUN_088146e0");

    char m_pad0[0x3b4];
    char m_3b4[1];
};

void CBrowserPresCtrlView::refreshView()
{
    CHBTrace trace(&traceBrowserView);
    trace.info(textBrowserView);
    (*(BrowserViewFn *)(*(char **)this + 0x140))(this, m_3b4);
    browserViewRefresh(m_3b4);
}
