/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrlParts.h"

struct SLauncherStatus {
    unsigned state;
    int hasFailed;
};

extern const CHBTraceInfo traceLauncherTimer __asm__("d_09cf8630");
extern const char sTick[] __asm__("s_095ecd98");
extern const char sStateIdle[] __asm__("s_095ecdb8");
extern const char sStateBusy[] __asm__("s_095ecde8");
extern const char sStateDone[] __asm__("s_095ece18");
extern const char sClosed[] __asm__("s_095ece48");
extern const char sCloseFailed[] __asm__("s_095ece6c");
extern const char sStateUnknown[] __asm__("s_095ece94");
extern const char sStatusFailed[] __asm__("s_095eceb0");
extern const char sClosedByRetries[] __asm__("s_095ecef4");
extern const char sRestartFailed[] __asm__("s_095ecf2c");
extern const char sLauncherFailed[] __asm__("s_095ecf78");

int osError() __asm__("FUN_08080a04");
int *errnoLocation() __asm__("FUN_0804acc0") __attribute__((const));

inline void onRestartFailed(int) {}

enum { LAUNCHER_STATE_IDLE, LAUNCHER_STATE_BUSY, LAUNCHER_STATE_DONE };
enum { LAUNCHER_GET_STATUS = 0x40080503, LAUNCHER_RESTART = 0x80040504 };

void CPMMEPlayerPresCtrl::onTimer(const STimerEvent &event)
{
    CHBTrace trace(&traceLauncherTimer);
    if (*event.timer == m_busyTimer) {
        trace.info(sTick);
        SLauncherStatus status = { 0, 0 };
        if (m_launcher.control(LAUNCHER_GET_STATUS, &status, sizeof(status), 0, 0) == 1) {
            switch (status.state) {
            case LAUNCHER_STATE_IDLE:
                trace.info(sStateIdle);
                break;
            case LAUNCHER_STATE_BUSY:
                trace.info(sStateBusy);
                break;
            case LAUNCHER_STATE_DONE:
                trace.info(sStateDone);
                if (m_launcher.close() == 1)
                    trace.info(sClosed);
                else
                    trace.info(sCloseFailed, m_launcher.error());
                m_busyTimer.stop();
                break;
            default:
                trace.info(sStateUnknown, status.state);
                break;
            }
        } else {
            int ioError = m_launcher.error();
            int systemError = osError();
            trace.info(sStatusFailed, ioError, systemError, *errnoLocation(), errorText(*errnoLocation()));
        }
        if (--m_launcherRetries == 0) {
            setLauncherReady(m_launcherRetries);
            m_busyTimer.stop();
            if (m_launcher.close() == 1)
                trace.info(sClosedByRetries);
        }
    }
    if (*event.timer == m_launcherTimer) {
        int ioError;
        SLauncherStatus status = { 0, 0 };
        if (m_launcher.control(LAUNCHER_GET_STATUS, &status, sizeof(status), 0, 0) == 1) {
            if (!status.hasFailed) {
                int restart = 1;
                unsigned command = LAUNCHER_RESTART;
                if (m_launcher.control(command, &restart, sizeof(restart), 0, 0) == 0) {
                    ioError = m_launcher.error();
                    int systemError = osError();
                    trace.info(sRestartFailed, command & 0x3fff, ioError, systemError, *errnoLocation(), errorText(*errnoLocation()));
                    onRestartFailed(ioError);
                    return;
                }
                m_busyTimer.start(1000, -1);
            }
        } else {
            ioError = m_launcher.error();
            trace.info(sLauncherFailed, ioError);
            if (--m_launcherRetries == 0) {
                setLauncherReady(m_launcherRetries);
                m_launcherTimer.stop();
                if (m_launcher.close() == 1) {
                    trace.info(sClosed);
                } else {
                    ioError = m_launcher.error();
                    osError();
                    trace.info(sCloseFailed, ioError);
                }
            }
        }
    }
    CPMMEMediaBase::onTimer(event);
}
