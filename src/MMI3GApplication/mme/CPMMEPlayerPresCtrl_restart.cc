/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEPlayerPresCtrlParts.h"

extern const CHBTraceInfo traceRestartMme __asm__("d_09cf83f0");
extern const char sRestartMme[] __asm__("s_095ed7e0");
extern const char sLauncherName[] __asm__("s_095ed800");
extern const char sOpenPassed[] __asm__("s_095ed80c");
extern const char sOpenFailed[] __asm__("s_095ed82c");
extern const char sAlreadyOpen[] __asm__("s_095ed864");
extern const char sAlreadyStarted[] __asm__("s_095ed888");
extern const char sStatusFailed[] __asm__("s_095ed8c4");

struct SLauncherStatus {
    unsigned state;
    int hasFailed;
};

int osError() __asm__("FUN_08080a04");
int *errnoLocation() __asm__("FUN_0804acc0");

enum { LAUNCHER_GET_STATUS = 0x40080503 };
enum { LAUNCHER_RETRIES = 10 };

void CPMMEPlayerPresCtrl::restartMme()
{
    unsigned command = LAUNCHER_GET_STATUS;
    CHBTrace trace(&traceRestartMme);
    trace.info(sRestartMme);
    if (!m_launcher.isOpen()) {
        if (m_launcher.open(sLauncherName, 1) == 1) {
            trace.info(sOpenPassed);
        } else {
            int ioError = m_launcher.error();
            trace.info(sOpenFailed, ioError, *errnoLocation());
            setLauncherReady(0);
            return;
        }
    } else {
        trace.info(sAlreadyOpen);
    }
    SLauncherStatus status = { 0, 0 };
    if (m_launcher.control(command, &status, sizeof(status), 0, 0) == 1) {
        if (!status.hasFailed) {
            m_launcherRetries = LAUNCHER_RETRIES;
            m_mediaStore->restart(1);
        } else {
            trace.info(sAlreadyStarted);
            setLauncherReady(1);
        }
    } else {
        int ioError = m_launcher.error();
        int systemError = osError();
        TRACE_INFO(trace, sStatusFailed, command & 0x3fff, ioError, systemError);
        m_launcherRetries = LAUNCHER_RETRIES;
        m_launcherTimer.start(2000, -1);
        return;
    }
}
