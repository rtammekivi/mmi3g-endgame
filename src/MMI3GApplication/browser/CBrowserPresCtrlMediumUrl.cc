/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceMediumUrl __asm__("d_09cfc68c");
extern const char msgNoMedium[] __asm__("s_09652738");

struct CBrowserMedium {
    CHBString url() const __asm__("FUN_0881f864");
};

struct CBrowserUrlMap {
    int current() __asm__("FUN_08820f6c");
    CHBString urlAt(int index) __asm__("FUN_088216e0");
    CBrowserMedium *medium() __asm__("FUN_088225c4");
};

class CBrowserPresCtrlMedium {
public:
    CHBString mediumUrl() __asm__("FUN_08812188");

private:
    char m_0[0x3b4];
    CBrowserUrlMap m_urls;
};

CHBString CBrowserPresCtrlMedium::mediumUrl()
{
    CHBTrace trace(&traceMediumUrl);
    if (m_urls.current() == -1) {
        trace.warning(msgNoMedium);
        return m_urls.urlAt(0);
    }
    return m_urls.medium()->url();
}
