/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int lmgrScreenshot(int display, const char *file) __asm__("FUN_085138a4");

struct CHBStringData {
    int m_data[3];
    int m_length;
    char m_16;
    char m_text[1];
};

class CScreenshotThread {
public:
    int run() __asm__("FUN_085effdc");

private:
    int m_data[11];
    int m_display;
    CHBStringData *m_file;
};

extern const CHBTraceInfo traceScreenshotRun __asm__("d_09ce2700");
extern const char sNotConfigured[] __asm__("s_09599604");
extern const char sFailed[] __asm__("s_0959964c");
extern const char sSaved[] __asm__("s_09599684");

int CScreenshotThread::run()
{
    CHBTrace trace(&traceScreenshotRun);
    if (m_display == -1 || m_file->m_length == 0) {
        trace.error(sNotConfigured);
        return -1;
    }
    int result = lmgrScreenshot(m_display, m_file->m_text);
    if (result)
        trace.error(sFailed, result);
    if (trace.isEnabled(64))
        trace.debug(sSaved, m_display, m_file->m_text);
    return -1;
}
