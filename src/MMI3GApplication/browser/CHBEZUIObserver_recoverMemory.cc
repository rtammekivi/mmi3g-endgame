/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CBrowserErrorDataC1ERK17CBrowserErrorInfo=0x083a5410 _ZN17CBrowserErrorDataD1Ev=0x083a5424 _ZN20CBrowserSerializableC2Ev=0x08f66b88 _ZN20CBrowserSerializableD2Ev=0x08f66bcc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094eeb78");
extern const char s_generic[] __asm__("s_094f0300");
extern const char s_image[] __asm__("s_094f0344");
extern const char s_rendering[] __asm__("s_094f0384");
extern const char s_windowClear[] __asm__("s_094f03c4");
extern const char s_noMemory[] __asm__("s_094f0404");
extern const char s_noImageMemory[] __asm__("s_094f0418");
extern const char s_sendError[] __asm__("s_094f0434");

extern const CHBTraceInfo traceWarning __asm__("d_09cd9a08");
extern const CHBTraceInfo traceObserver __asm__("d_09cd99e4");


class CBrowserSerializable {
public:
    CBrowserSerializable();
    ~CBrowserSerializable();
};

struct CBrowserErrorInfo : public CBrowserSerializable {
    int m_window;
    int m_error;
    CHBString m_text;
};

class CBrowserErrorData {
public:
    CBrowserErrorData(const CBrowserErrorInfo &info);
    ~CBrowserErrorData();

private:
    int m_0[2];
};

void postEvent(const CBrowserErrorData &data) __asm__("FUN_083b7414");
int clearWindow(void *browser, void *pane) __asm__("FUN_08a42d88");

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

void CHBEZUIObserver::recoverMemory(unsigned flags)
{
    if (!m_front) {
        hbAssertFailed(1747, s_file);
        return;
    }
    bool generic = (flags & 4) != 0;
    if (generic) {
        CHBTrace trace(&traceWarning);
        trace.info(s_generic, flags);
    }
    bool image = (flags & 8) != 0;
    if (image) {
        CHBTrace trace(&traceWarning);
        trace.info(s_image, flags);
    }
    if ((flags & 16) != 0) {
        CHBTrace trace(&traceWarning);
        trace.info(s_rendering, flags);
    }
    if (generic || image) {
        CBrowserErrorInfo error;
        if (generic) {
            void *browser = m_front->browser();
            void *pane = m_front->pane(m_front->m_panel);
            if (isSet(browser) & isSet(pane)) {
                CHBTrace trace(&traceWarning);
                int result = clearWindow(browser, pane);
                if (result) {
                    m_front->stopLoading();
                    m_312 = 1;
                }
                trace.info(s_windowClear, result);
            }
            error.m_window = m_front->m_panel;
            error.m_error = 38;
            error.m_text = s_noMemory;
        } else {
            error.m_window = m_front->m_panel;
            error.m_error = 39;
            error.m_text = s_noImageMemory;
        }
        {
            CHBTrace trace(&traceObserver);
            trace.info(s_sendError, error.m_text.c_str(), error.m_error, error.m_window);
        }
        postEvent(CBrowserErrorData(error));
    }
}
