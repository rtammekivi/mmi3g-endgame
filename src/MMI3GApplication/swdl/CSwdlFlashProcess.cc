/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_progressTrace __asm__("d_09cf598c");
extern const char s_initiated[] __asm__("s_095cff00");
extern const char s_checkError[] __asm__("s_095cff20");
extern const char s_finished[] __asm__("s_095cff48");
extern const char s_processError[] __asm__("s_095cff60");
extern const char s_progress[] __asm__("s_095cff78");
int *errnoAddress() __asm__("FUN_0804acc0");
char *strerror(int error) __asm__("FUN_080491bc");
int sendControl(int fd, unsigned code, void *data, int size, int) __asm__("FUN_086e8bdc");

struct CSwdlFlashListener {
    virtual void v0();
    virtual void v1();
    virtual void reportProgress(int percent);
    virtual void reportError(int error);
};

struct CSwdlFlashTimer {
    int accept(int job) __asm__("FUN_086ed146");
    void restart(int time, int count) __asm__("FUN_086ed104");
    int m_0[5];
};

struct CSwdlFlashProcess {
    void checkProgress(int job) __asm__("FUN_086eef34");
    int m_0[4];
    CSwdlFlashListener *m_listener;
    CSwdlFlashTimer m_timer;
    int m_file;
    unsigned char m_progress;
};

void CSwdlFlashProcess::checkProgress(int job)
{
    CHBTrace trace(&s_progressTrace);
    if (m_timer.accept(job)) {
        trace.info(s_initiated);
        if (sendControl(m_file, 0xc0010505, &m_progress, 1, 0)) {
            trace.error(s_checkError, strerror(*errnoAddress()));
            m_listener->reportError(160);
        } else if (m_progress == 200) {
            trace.info(s_finished);
        } else if (m_progress == 201) {
            trace.error(s_processError);
            m_listener->reportError(161);
        } else {
            trace.info(s_progress, m_progress);
            m_progress += 10;
            if (m_progress > 100)
                m_progress = 100;
            m_timer.restart(3000, 1);
        }
        m_listener->reportProgress(m_progress);
    }
}
