/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIiEC1ERKS0_=0x0806c508 _ZN13CSystemUptimeC1ERKS_=0x0876cfbc _ZN13CSystemUptimeD1Ev=0x0876cffc _ZN7CHBListIiED1Ev=0x0804d4b0 _ZN10CClockTimeC1Ev=0x08c7c45a */
#include "CEngineeringAccessPresCtrlSystem.h"

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04b2c");
extern const char sRequestReadIntKey[] __asm__("s_096e0838");
extern const char sSystemToneSlider[] __asm__("s_096e0874");
extern const char sPlaySystemToneChoice[] __asm__("s_096e088c");
extern const char sGotDataOkFromInterface[] __asm__("s_096e08a8");
extern const char sOneOrMoreDevicesWaitingForDownload[] __asm__("s_096e08c4");
extern const char sNoDevicesWaitingForDownloadListIs[] __asm__("s_096e08f4");
extern const char sTheVectorIsNotEmpty[] __asm__("s_096e092c");
extern const char sEngKeysLoaded[] __asm__("s_096e0948");
extern const char sProdKeysLoaded[] __asm__("s_096e0958");
extern const char sNoKeysAvailable[] __asm__("s_096e096c");
extern const char sProcessorLoad[] __asm__("s_096e0980");
extern const char sFreeMemory[] __asm__("s_096e0994");
extern const char sRequestReadIntDataForKeyIsNotAvailable[] __asm__("s_096e09a4");
extern const char sRequestReadIntDataForKeyIsAvailable[] __asm__("s_096e0a10");
extern const char sRequestReadIntKeyIsInvalid[] __asm__("s_096e0a68");

void convertSystemState(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result) __asm__("FUN_089430fc");
void convertVariant(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result) __asm__("FUN_08943158");
unsigned getCPUUsage(unsigned milliseconds) __asm__("FUN_09078bc4");
int getFreeMemory() __asm__("FUN_09078cbc");

static inline void convertPersistent(int persistent, int &result)
{
    switch (persistent) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    }
}

void CEngineeringAccessPresCtrlSystem::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    int value = 0;
    int &result = value;
    m_status = ENG_TRANSACTION_FAILED;
    switch (key) {
    case 0x50002: {
        int persistent = mSPHOnOffProxyPtr->getPersistent(m_60);
        if (m_60 == 2) {
            convertPersistent(persistent, value);
            m_status = ENG_OK;
        }
        break;
    }
    case 0x50024: {
        int mode = mSPHSelfDiagnosisTriggerProxyPtr->getTuner(m_60);
        if (m_60 == 2) {
            switch (mode) {
            case 0:
                value = 1;
                break;
            case 1:
                value = 0;
                break;
            default:
                value = 1;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x50025: {
        int mode = mSPHSelfDiagnosisTriggerProxyPtr->getTelephony(m_60);
        if (m_60 == 2) {
            switch (mode) {
            case 0:
                value = 1;
                break;
            case 1:
                value = 0;
                break;
            default:
                value = 1;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x50035:
        trace.info(sSystemToneSlider, m_268);
        value = m_268;
        m_status = ENG_OK;
        break;
    case 0x50036:
        trace.info(sPlaySystemToneChoice, m_272);
        if (m_272) {
            value = 1;
            m_status = ENG_OK;
        } else {
            m_status = ENG_OK;
        }
        return;
    case 0x50000: {
        int wakeupReason = mSGOnOffProxyPtr->getWakeupReason(m_60);
        if (m_60 == 2) {
            if (wakeupReason == 1)
                value = 2;
            else
                value = 0;
            m_status = ENG_OK;
        }
        break;
    }
    case 0x50001: {
        int systemState = mSGOnOffProxyPtr->getSystemState(m_60);
        if (m_60 == 2) {
            convertSystemState(this, systemState, result);
            m_status = ENG_OK;
        }
        break;
    }
    case 0x50003: {
        int applicationState = mSGOnOffProxyPtr->getApplicationState(m_60);
        if (m_60 == 2) {
            switch (applicationState) {
            case 0:
                value = 0;
                break;
            case 3:
                value = 1;
                break;
            default:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x50004: {
        int variant = mSGOnOffProxyPtr->getVariant(m_60);
        if (m_60 == 2) {
            convertVariant(this, variant, value);
            m_status = ENG_OK;
        }
        break;
    }
    case 0x50005: {
        int applicationState = mSGOnOffProxyPtr->getApplicationState(m_60);
        if (m_60 == 2) {
            value = applicationState;
            m_status = ENG_OK;
        }
        break;
    }
    case 0x5002b: {
        CHBList<int> devices(mSPSwdlDevCtrlProxyPtr->getWaitingDevices(m_60));
        if (m_60 == 2) {
            trace.info(sGotDataOkFromInterface);
            if (devices.count() > 0) {
                if (trace.isEnabled(64))
                    trace.debug(sOneOrMoreDevicesWaitingForDownload, devices.count());
                value = 0;
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sNoDevicesWaitingForDownloadListIs, devices.count());
                value = 1;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x5002c: {
        CHBList<int> devices(mSPSwdlDevCtrlProxyPtr->getFailedDevices(m_60));
        value = 1;
        m_status = ENG_OK;
        if (m_60 == 2 && devices.count() > 0) {
            if (trace.isEnabled(64))
                trace.debug(sTheVectorIsNotEmpty, devices.count());
            value = 0;
        }
        break;
    }
    case 0x5002a: {
        int downloadState = mSPSwdlDevCtrlProxyPtr->getDownloadState(m_60);
        if (m_60 == 2) {
            switch (downloadState) {
            case 1:
                value = 1;
                break;
            case 0:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x5000a:
        m_uptimeRequests |= 1 << UPTIME_HOURS;
        mSPHOnOffProxyPtr->requestUptime();
        return;
    case 0x5000b:
        m_uptimeRequests |= 1 << UPTIME_MINUTES;
        mSPHOnOffProxyPtr->requestUptime();
        return;
    case 0x5000c: {
        CSystemUptime startTime(mSPHOnOffProxyPtr->getStartTime(m_60));
        if (m_60 == 2) {
            CClockTime time;
            startTime.get(time);
            value = time.m_clock.m_hours;
            m_status = ENG_OK;
        }
        break;
    }
    case 0x5000d: {
        CSystemUptime startTime(mSPHOnOffProxyPtr->getStartTime(m_60));
        if (m_60 == 2) {
            CClockTime time;
            startTime.get(time);
            value = time.m_clock.m_minutes;
            m_status = ENG_OK;
        }
        break;
    }
    case 0x5000e: {
        CSystemUptime startTime(mSPHOnOffProxyPtr->getStartTime(m_60));
        if (m_60 == 2) {
            CClockTime time;
            startTime.m_time.get(time, 0);
            value = time.m_clock.m_hours;
            m_status = ENG_OK;
        }
        break;
    }
    case 0x5000f: {
        CSystemUptime startTime(mSPHOnOffProxyPtr->getStartTime(m_60));
        if (m_60 == 2) {
            CClockTime time;
            startTime.m_time.get(time, 0);
            value = time.m_clock.m_minutes;
            m_status = ENG_OK;
        }
        break;
    }
    case 0x50010:
        value = 160;
        break;
    case 0x50011:
        value = 160;
        break;
    case 0x50012:
        value = 160;
        break;
    case 0x50013:
        value = 160;
        break;
    case 0x50029: {
        int keys = mSGDTCPParamLoaderProxyPtr->getKeys(m_60);
        if (m_60 == 2) {
            switch (keys) {
            case 1:
                trace.info(sEngKeysLoaded);
                value = 0;
                break;
            case 2:
                trace.info(sProdKeysLoaded);
                value = 1;
                break;
            case 0:
                trace.info(sNoKeysAvailable);
                value = 255;
                break;
            default:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x5003b:
        value = getCPUUsage(1000);
        trace.info(sProcessorLoad, value);
        m_status = ENG_OK;
        break;
    case 0x5003f:
        value = getFreeMemory();
        trace.info(sFreeMemory, value);
        m_status = ENG_OK;
        break;
    case 0x50040: {
        int constellation = lsdConstellation();
        if (constellation == 1)
            value = 0;
        else if (constellation == 2)
            value = 1;
        m_status = ENG_OK;
        break;
    }
    default:
        value = -1;
        m_status = ENG_INVALID_KEY;
        break;
    }
    switch (m_status) {
    case ENG_TRANSACTION_FAILED:
        trace.info(sRequestReadIntDataForKeyIsNotAvailable, key, value);
        break;
    case ENG_OK:
        trace.info(sRequestReadIntDataForKeyIsAvailable, key, value);
        break;
    default:
        trace.info(sRequestReadIntKeyIsInvalid, key);
        break;
    }
    m_listener->responseReadInt(1, key, value, m_status);
}
