/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBWorkerC2Ev=0x08c781e8 _ZN9CHBWorkerD2Ev=0x08c78280 _ZTV20CVideoWatchdogWorker=0x09514144 _ZdlPv=0x0807e414 _ZN31CVideoWatchdogNotificationEventnwEj=0x0807e738 _ZN31CVideoWatchdogNotificationEventC1ERK26CVideoWatchdogNotification=0x084307c8 _ZN20CVideoWatchdogWorkerC2EP13CVideoManagerP9CIODevicei=0x08430628 _ZN20CVideoWatchdogWorkerD1Ev=0x084306a0 _ZN20CVideoWatchdogWorkerD0Ev=0x084306fc _ZN26CVideoWatchdogNotificationC1ERK18CVideoWatchdogInfo=0x08430550 _ZN26CVideoWatchdogNotificationD1Ev=0x0843057c */
#include "CHBTrace.h"
#include "CVideoWatchdogWorker.h"

extern const CHBTraceInfo traceVideoWatchdogWorkerInit __asm__("d_09cdbf78");
extern const CHBTraceInfo traceVideoWatchdogWorkerDestructor __asm__("d_09cdbf6c");
extern const CHBTraceInfo traceVideoWatchdogWorkerExecute __asm__("d_09cdbf84");
extern const char msgVideoWatchdogWorkerCtor[] __asm__("s_0951419c");
extern const char msgVideoWatchdogWorkerDtor[] __asm__("s_095141c0");
extern const char msgWaitNoError[] __asm__("s_095141e4");
extern const char msgWaitSentNotification[] __asm__("s_09514230");
extern const char msgWaitDriverTimeout[] __asm__("s_09514294");
extern const char msgWaitTimeout[] __asm__("s_09514304");
extern const char msgWaitOtherError[] __asm__("s_09514350");
extern const char msgWaitError[] __asm__("s_095143a4");
extern const char msgNoDevice[] __asm__("s_095143f0");

CVideoWatchdogNotificationEvent *CVideoWatchdogNotificationEvent::create(const CVideoWatchdogNotification &data)
{
    return new CVideoWatchdogNotificationEvent(data);
}

CVideoWatchdogWorker::CVideoWatchdogWorker(CVideoManager *manager, CIODevice *device, int timeout)
    : m_manager(manager), m_device(device), m_timeout(timeout), m_56(0), m_state(1)
{
    CHBTrace trace(&traceVideoWatchdogWorkerInit);
    trace.info(msgVideoWatchdogWorkerCtor);
}

CVideoWatchdogWorker::~CVideoWatchdogWorker()
{
    CHBTrace trace(&traceVideoWatchdogWorkerDestructor);
    trace.info(msgVideoWatchdogWorkerDtor);
    m_manager = 0;
    m_device = 0;
}

int CVideoWatchdogWorker::execute()
{
    CHBTrace trace(&traceVideoWatchdogWorkerExecute);
    int delay = 1000;
    if (m_device) {
        unsigned status = 0;
        CVideoWatchdogInfo info;
        m_device->devctl(DEVCTL_VWD_WAIT_FOR_ERROR, &status, sizeof(status), 0, m_timeout);
        int result = m_device->lastResult();
        switch (result) {
        case 0:
            trace.info(msgWaitNoError);
            if (status != 0) {
                info.m_type = 2;
                info.m_status = status;
                CVideoWatchdogNotificationEvent::create(CVideoWatchdogNotification(info))->post();
                delay = 0;
                trace.info(msgWaitSentNotification, status);
            } else {
                delay = 0;
                trace.info(msgWaitDriverTimeout, status);
            }
            m_state = 0;
            break;
        case 1:
            trace.info(msgWaitTimeout);
            delay = 0;
            m_state = 1;
            break;
        case 2:
            delay = 1000;
            m_state = 2;
            break;
        case 3:
            trace.error(msgWaitOtherError, result);
            if (m_state != 3) {
                info.m_type = 3;
                info.m_status = (unsigned)-1;
                CVideoWatchdogNotificationEvent::create(CVideoWatchdogNotification(info))->post();
            }
            delay = 1000;
            m_state = 3;
            break;
        default:
            info.m_type = 3;
            info.m_status = (unsigned)-1;
            CVideoWatchdogNotificationEvent::create(CVideoWatchdogNotification(info))->post();
            trace.error(msgWaitError, result);
            m_state = 3;
            break;
        }
    } else {
        trace.error(msgNoDevice);
    }
    return delay;
}
