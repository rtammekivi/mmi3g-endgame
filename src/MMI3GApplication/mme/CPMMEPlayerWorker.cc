/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBWorkerThreadC2Ev=0x08c781e8 _ZN9CIODeviceC1Ev=0x0807ff34 _ZTV17CPMMEPlayerWorker=0x09629e78 _ZN17CPMMEPlayerWorkerC1Ev=0x087d6138 */
#include "CPMMEPlayerWorker.h"

extern SMmeLauncherStatus launcherStatus __asm__("d_09a39d20");
extern const CHBTraceInfo tracePlayerWorkerCtor __asm__("d_09cfa6ac");
extern const CHBTraceInfo tracePlayerWorkerExecute __asm__("d_09cfa694");
extern const char sBCWTCPMMEPlayerWorkerCtor[] __asm__("s_09629ed0");
extern const char sMmelauncher[] __asm__("s_09629ef0");
extern const char sBCWTMMmeLauncherOpenPASSED[] __asm__("s_09629efc");
extern const char sBCWTMMmeLauncherOpenError[] __asm__("s_09629f20");
extern const char sBCWTCPMMEPlayerWorkerSendEvent[] __asm__("s_09629f68");
extern const char sBCWTMMmeLauncherClosePASSED[] __asm__("s_09629f90");
extern const char sBCWTMMmeLauncherCloseError[] __asm__("s_09629fb4");
extern const char sBCWTMMmeLauncherDevctlPASSED[] __asm__("s_09629fdc");
extern const char sBCWTStateChangedToMMELAUNCHERSTATE[] __asm__("s_0962a010");
extern const char sBCWTStateChangedToMMELAUNCHERSTATE2[] __asm__("s_0962a040");
extern const char sBCWTStateChangedToMMELAUNCHERSTATE3[] __asm__("s_0962a070");
extern const char sBCWTUnknownState[] __asm__("s_0962a0a0");
extern const char sBCWTMMmeLauncherDevctlError[] __asm__("s_0962a0bc");

CPMMEPlayerWorker::CPMMEPlayerWorker() : m_timeout(500)
{
    CHBTrace trace(&tracePlayerWorkerCtor);
    trace.info(sBCWTCPMMEPlayerWorkerCtor);
    launcherStatus.state = 0;
    launcherStatus.result = 0;
    if (m_mmeLauncher.open(sMmelauncher, 1) == 1)
        trace.info(sBCWTMMmeLauncherOpenPASSED);
    else
        trace.info(sBCWTMMmeLauncherOpenError, m_mmeLauncher.lastResult());
}

int CPMMEPlayerWorker::execute()
{
    CHBTrace trace(&tracePlayerWorkerExecute);
    if (launcherStatus.state == MMELAUNCHER_STATE_DONE) {
        CPMMEPlayerEvent::create(SPlayerEvent(0x502, 1))->post();
        trace.info(sBCWTCPMMEPlayerWorkerSendEvent);
        if (m_mmeLauncher.close() == 1)
            trace.info(sBCWTMMmeLauncherClosePASSED);
        else
            trace.info(sBCWTMMmeLauncherCloseError, m_mmeLauncher.lastResult());
        return -1;
    }
    launcherStatus.state = MMELAUNCHER_STATE_IDLE;
    int result = m_mmeLauncher.devctl(DEVCTL_MMELAUNCHER_WAIT_FOR_STATE, &launcherStatus, sizeof(launcherStatus), 0, 500);
    trace.info(sBCWTMMmeLauncherDevctlPASSED, 0x503, launcherStatus.state & 0x3fff,
               launcherStatus.result);
    if (result == 1) {
        switch (launcherStatus.state) {
        case MMELAUNCHER_STATE_IDLE:
            trace.info(sBCWTStateChangedToMMELAUNCHERSTATE);
            break;
        case MMELAUNCHER_STATE_BUSY:
            trace.info(sBCWTStateChangedToMMELAUNCHERSTATE2);
            break;
        case MMELAUNCHER_STATE_DONE:
            trace.info(sBCWTStateChangedToMMELAUNCHERSTATE3);
            break;
        default:
            trace.info(sBCWTUnknownState, launcherStatus.state);
            break;
        }
    } else {
        trace.info(sBCWTMMmeLauncherDevctlError, m_mmeLauncher.lastResult());
    }
    result = m_timeout;
    return result;
}
