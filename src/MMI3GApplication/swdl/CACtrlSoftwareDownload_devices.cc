/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceMmiLast __asm__("d_09ce38dc");
extern const CHBTraceInfo traceDeadDevice __asm__("d_09ce3858");
extern const CHBTraceInfo traceNotReconnected __asm__("d_09ce3864");
extern const CHBTraceInfo traceKeepAlive __asm__("d_09ce38a0");
extern const CHBTraceInfo traceCleanup __asm__("d_09ce38e8");
extern const CSwdlString mmiName __asm__("d_09ce4e1c");
extern int isMmiRenamed __asm__("d_09a3846c");
extern int isMmiReplaced __asm__("d_09a38470");
extern char isMmiIdKnown __asm__("d_09ce3c24");
extern unsigned mmiId __asm__("d_09ce3c2c");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sSendErrorAsDownloadIsAbortedAnd[] __asm__("s_095b3ea4");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sSendErrorAsDownloadIsAbortedAnd2[] __asm__("s_095b3ef4");

unsigned CACtrlSoftwareDownload::updateMmiAsLastDevice(unsigned id, int isReset)
{
    CHBTrace trace(&traceMmiLast);
    if (isReset) {
        isMmiRenamed = 0;
        isMmiReplaced = 0;
        return 0;
    }
    unsigned result = id;
    if (!isMmiIdKnown) {
        mmiId = m_ids->mmiId();
        isMmiIdKnown = 1;
    }
    CSwdlString name;
    CSwdlDevice *device = m_container->deviceTable().findByBusId(id, sEmpty);
    if (device)
        name = device->name();
    if ((id & 0xffff) == m_ids->mmiAddress() && !isMmiReplaced && name == mmiName) {
        isMmiRenamed = 1;
        mmiId = id;
        result = m_container->newMmiId(1);
    }
    if (m_ids->mmiId() == result && isMmiRenamed) {
        if (m_container->deviceTable().findByName(mmiName, 0)) {
            result = mmiId;
            isMmiRenamed = 0;
            isMmiReplaced = 1;
        }
    } else if (isMmiReplaced) {
        result = m_ids->mmiId();
        isMmiReplaced = 0;
    }
    return result;
}

void CACtrlSoftwareDownload::logDevices(int isStarted)
{
    if (isStarted) {
        m_container->logEvent(currentDevices()->dumpUniqueNames(), 273, sEmpty, -1);
        m_container->setDevicesLogged(1);
    } else if (m_container->areDevicesLogged()) {
        m_container->logEvent(currentDevices()->dumpUniqueNames(), 274, sEmpty, -1);
        m_container->setDevicesLogged(0);
    }
}

int CACtrlSoftwareDownload::errorCode(unsigned id, int isOpen)
{
    int type = currentDevices()->downloadError(id);
    int code;
    if (isOpen) {
        code = 33;
        if (type == 9)
            code = 65;
        else if (type == 10)
            code = 66;
        else if (type == 11)
            code = 67;
        else if (type == 12)
            code = 68;
        else if (type == 13)
            code = 69;
        else if (type == 14)
            code = 70;
        else if (type == 39)
            code = 86;
        else if (type == 15)
            code = 71;
        else if (type == 16)
            code = 72;
        else if (type == 17)
            code = 73;
        else if (type == 18)
            code = 74;
        else if (type == 19)
            code = 75;
        else if (type == 22)
            code = 88;
        else if (type == 23)
            code = 89;
        else if (type == 24)
            code = 90;
        else if (type == 25)
            code = 91;
        else if (type == 26)
            code = 92;
        else if (type == 20)
            code = 76;
        else if (type == 21)
            code = 77;
        else if (type == 35)
            code = 79;
        else if (type == 37)
            code = 81;
        else if (type == 36)
            code = 99;
        else if (type == 38)
            code = 82;
    } else {
        code = 35;
        if (type == 9)
            code = 49;
        else if (type == 10)
            code = 50;
        else if (type == 11)
            code = 51;
        else if (type == 12)
            code = 52;
        else if (type == 13)
            code = 53;
        else if (type == 14)
            code = 54;
        else if (type == 39)
            code = 87;
        else if (type == 15)
            code = 55;
        else if (type == 16)
            code = 56;
        else if (type == 17)
            code = 57;
        else if (type == 18)
            code = 58;
        else if (type == 19)
            code = 59;
        else if (type == 22)
            code = 93;
        else if (type == 23)
            code = 94;
        else if (type == 24)
            code = 95;
        else if (type == 25)
            code = 97;
        else if (type == 26)
            code = 98;
        else if (type == 22)
            code = 93;
        else if (type == 23)
            code = 94;
        else if (type == 20)
            code = 60;
        else if (type == 21)
            code = 61;
        else if (type == 35)
            code = 83;
        else if (type == 37)
            code = 84;
        else if (type == 36)
            code = 100;
        else if (type == 38)
            code = 85;
    }
    return code;
}

void CACtrlSoftwareDownload::waitForDeadDevice(unsigned id)
{
    CHBTrace trace(&traceDeadDevice);
    if (!m_container->downloadState().isFinished())
        currentDevices()->setEvent(id, 15, 1);
    m_timers->stopKeepAlive(id, 1);
    m_timers->startKeepAlive(id);
    currentDevices()->clearKeepAlive(id);
    announceAndTriggerCriticalUnlock();
}

void CACtrlSoftwareDownload::waitForDevicesNotReconnected()
{
    CHBTrace trace(&traceNotReconnected);
    announceAndTriggerCriticalUnlock();
    m_container->resetDevicesWithRestingError();
    if (!m_container->downloadState().isFinished())
        currentDevices()->setEvent(m_ids->mmiId(), 14, 1);
    m_timers->startWaitForDevices();
}

void CACtrlSoftwareDownload::keepAliveProcessing(unsigned id)
{
    CHBTrace trace(&traceKeepAlive);
    if (m_states.stateOf(id) == 5 && currentDevices()->isKeepAliveRunning(id))
        m_timers->startKeepAlive(id);
    if (currentDevices()->isKeepAliveRequested(id)) {
        m_container->logEvent(currentDevices()->uniqueName(id), 291, sEmpty, -1);
        m_timers->startKeepAlive(id);
        currentDevices()->clearKeepAlive(id);
        m_container->restartKeepAlive(id);
    }
}

void CACtrlSoftwareDownload::cleanupFileProcessing(unsigned id)
{
    CHBTrace trace(&traceCleanup);
    if (m_timers->stopProcessing(id)) {
        m_timers->stopFileProcessing(id);
        if (currentDevices()->transferState(id) == 1) {
            if (!currentDevices()->isReadRetried(id)) {
                if (!currentDevices()->openMode(id))
                    m_stub->setOpenFileError(id, 32, 40);
                else
                    m_stub->setOpenSystemFileError(id, 32, 40);
            } else {
                currentDevices()->setReadRetried(id, 0);
                trace.info(sSendErrorAsDownloadIsAbortedAnd, sPrefix);
                sendGetBlockError(id, 40);
            }
        } else if (currentDevices()->transferState(id) == 3) {
            trace.info(sSendErrorAsDownloadIsAbortedAnd2, sPrefix);
            sendGetBlockError(id, 40);
        }
        m_stub->unblockOpenFile();
        m_stub->unblockOpenSystemFile();
        m_stub->unblockGetBlock();
        m_stub->unblockGetBlockEx();
    }
}

void CACtrlSoftwareDownload::logUserDecision(int isRetry, unsigned id)
{
    int event;
    switch (currentDevices()->downloadError(id)) {
    case 11:
        event = isRetry ? 307 : 321;
        break;
    case 10:
        event = isRetry ? 306 : 320;
        break;
    case 9:
        event = isRetry ? 305 : 319;
        break;
    case 12:
        event = isRetry ? 308 : 322;
        break;
    case 13:
        event = isRetry ? (m_isSecondError ? 332 : 309) : 323;
        break;
    case 14:
        event = isRetry ? 310 : 324;
        break;
    case 39:
        event = isRetry ? 384 : 385;
        break;
    case 15:
        event = isRetry ? 311 : 325;
        break;
    case 16:
        event = isRetry ? 312 : 326;
        break;
    case 18:
        event = isRetry ? 314 : 328;
        break;
    case 19:
        event = isRetry ? (m_isSecondError ? 333 : 315) : 329;
        break;
    case 20:
        event = isRetry ? 316 : 330;
        break;
    case 21:
        event = isRetry ? 317 : 331;
        break;
    case 22:
        event = isRetry ? 340 : 341;
        break;
    case 23:
        event = isRetry ? 342 : 343;
        break;
    case 24:
        event = isRetry ? 344 : 345;
        break;
    case 25:
        event = isRetry ? 346 : 347;
        break;
    case 26:
        event = isRetry ? 348 : 349;
        break;
    case 17:
        event = isRetry ? 313 : 327;
        break;
    case 38:
        event = isRetry ? 336 : 338;
        break;
    case 37:
        event = isRetry ? 337 : 339;
        break;
    case 36:
        event = isRetry ? 350 : 351;
        break;
    case 35:
        event = isRetry ? 334 : 335;
        break;
    default:
        event = isRetry ? 304 : 318;
        break;
    }
    m_container->logEvent(currentDevices()->uniqueName(id), event, sEmpty, -1);
}
