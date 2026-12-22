/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14SBrowserMediumC1ERKS_=0x090757c8 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceMediaListChanged __asm__("d_09cfc278");
extern const char msgInstanceName[] __asm__("s_09652f04");
extern const char msgMediaListUpdated[] __asm__("s_09654884");
extern const char textTrue[] __asm__("s_096548b0");
extern const char textFalse[] __asm__("s_096548b8");
extern const char msgMedium[] __asm__("s_096548c0");
extern const CHBString mainInstanceName __asm__("d_09cfc264");

struct SBrowserMedium {
    SBrowserMedium(const SBrowserMedium &other);

    int m_id;
    int m_type;
    CHBString m_name;
    int m_unmounted;
    int m_state;
};

class CBrowserMediumList {
public:
    int size() const { return m_size; }
    const SBrowserMedium &operator[](int i) const __asm__("FUN_08818e78");

private:
    int m_size;
};

class CBrowserMediaMgr {
public:
    void getMediaList(CBrowserMediumList &list) __asm__("FUN_088229b4");

private:
    int m_0[33];
};

class CBrowserActivation {
public:
    const char *name() const __asm__("FUN_0881f348");

private:
    int m_0[3];
};

class CBrowserPresCtrl {
public:
    void setAttributeValid(unsigned id) __asm__("FUN_0913d78c");
    void onMediaListChanged() __asm__("FUN_08818ec0");

private:
    int m_0[32];
    CBrowserMediumList m_mediaList;
    int m_132[204];
    CBrowserMediaMgr m_mediaMgr;
    CBrowserActivation m_activation;
};

void CBrowserPresCtrl::onMediaListChanged()
{
    CHBTrace trace(&traceMediaListChanged);
    CHBString instanceName(m_activation.name());
    if (trace.isEnabled(64))
        trace.debug(msgInstanceName, instanceName.c_str());
    if (instanceName != mainInstanceName)
        return;
    CBrowserMediumList &list = m_mediaList;
    m_mediaMgr.getMediaList(list);
    setAttributeValid(0xc0000005);
    trace.info(msgMediaListUpdated);
    for (int i = 0; i < list.size(); i++) {
        SBrowserMedium medium(list[i]);
        if (trace.isEnabled(64))
            trace.debug(msgMedium, i, medium.m_id, medium.m_type, medium.m_state, medium.m_name.c_str(),
                        medium.m_unmounted ? textTrue : textFalse);
    }
}
