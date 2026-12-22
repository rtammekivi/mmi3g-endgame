/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -D__QNX__ -D__QNXNTO__ -D__SH__ -D__LITTLEENDIAN__ -D__unix__ -Iqnx/include */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include <sys/slog.h>
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDvdSlog __asm__("d_09cf9c24");
extern const char sReadErrorSense[] __asm__("s_0960c344");
extern const char sResetSense[] __asm__("s_0960c354");
extern const char sDvdEventReceived[] __asm__("s_0960c364");
extern const char sReadErrorFound[] __asm__("s_0960c378");
extern const char sNoReadError[] __asm__("s_0960c390");
extern const char sResetFound[] __asm__("s_0960c3ac");

int hbRead(int fd, void *buffer, int size) __asm__("FUN_0804af98");

class CDvdDriveErrorEvent {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void post();
};

CDvdDriveErrorEvent *createDvdDriveErrorEvent(const short &reset) __asm__("FUN_087b26a0");

class CDvdSlogMonitor {
public:
    int poll() __asm__("FUN_087b26d8");

private:
    char m_0[44];
    int m_slog;
    int m_events[0x1000];
};

int CDvdSlogMonitor::poll()
{
    CHBTrace trace(&traceDvdSlog);
    CHBString readError(sReadErrorSense);
    CHBString reset(sResetSense);
    int *events = m_events;
    int size = hbRead(m_slog, events, sizeof(m_events));
    if (size == -1)
        return 2000;
    unsigned count = size / sizeof(int);
    if (count == 0)
        return 2000;
    int words;
    for (int *evp = events; evp < &m_events[count]; evp += words) {
        int major = _SLOG_GETMAJOR(evp[1]);
        int minor = _SLOG_GETMINOR(evp[1]);
        words = _SLOG_GETCOUNT(evp[0]) + _SLOG_HDRINTS;
        int hasText = _SLOG_GETTEXT(evp[0]);
        bool dvdEvent = major == 5 && minor == 0;
        if (dvdEvent) {
            trace.info(sDvdEventReceived);
            if (hasText) {
                const char *message = (const char *)&evp[_SLOG_HDRINTS];
                CHBString text(message);
                CHBStringIterator found = text.find(readError);
                if (found != text.end()) {
                    trace.info(sReadErrorFound, message);
                    createDvdDriveErrorEvent(1)->post();
                } else {
                    trace.info(sNoReadError);
                    found = text.find(reset);
                    if (found != text.end()) {
                        trace.info(sResetFound, message);
                        createDvdDriveErrorEvent(0)->post();
                    }
                }
            }
        }
    }
    return 2000;
}
