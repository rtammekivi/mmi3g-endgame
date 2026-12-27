/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN14CFBlockKeyListC1ERKS_=0x08063318 _ZN14CFBlockKeyListD1Ev=0x0806318c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZTV29CPDeviceAudiNetworkMasterImpl=0x099e26ec _ZN25CPDeviceAudiNetworkMasterC2EP20CNetworkMasterConfig=0x09211d48 _ZN25CPDeviceAudiNetworkMasterD2Ev=0x092116b8 _ZN18CSGOnOffClientBaseC2EPv=0x08769b10 _ZN18CSGOnOffClientBaseD2Ev=0x08769b7c _ZN24CHBMOSTControlClientBaseC2EPv=0x08c5626c _ZN24CHBMOSTControlClientBaseD2Ev=0x08c562d8 _ZN37CSGNetworkMasterDiagnosticsClientBaseC2EPv=0x09373880 _ZN37CSGNetworkMasterDiagnosticsClientBaseD2Ev=0x093738ec _ZN29CPDeviceAudiNetworkMasterImplC1EP20CNetworkMasterConfig=0x092118a8 _ZN29CPDeviceAudiNetworkMasterImplD1Ev=0x0921180c _ZN29CPDeviceAudiNetworkMasterImplD0Ev=0x09211720 _ZThn24_N29CPDeviceAudiNetworkMasterImplD1Ev=0x09211800 _ZThn24_N29CPDeviceAudiNetworkMasterImplD0Ev=0x09211714 _ZThn40_N29CPDeviceAudiNetworkMasterImplD1Ev=0x092117f4 _ZThn40_N29CPDeviceAudiNetworkMasterImplD0Ev=0x09211708 _ZThn52_N29CPDeviceAudiNetworkMasterImplD1Ev=0x092117e8 _ZThn52_N29CPDeviceAudiNetworkMasterImplD0Ev=0x092116fc _ZThn68_N29CPDeviceAudiNetworkMasterImplD1Ev=0x092117dc _ZThn68_N29CPDeviceAudiNetworkMasterImplD0Ev=0x092116f0 _ZThn80_N29CPDeviceAudiNetworkMasterImplD1Ev=0x092117d0 _ZThn80_N29CPDeviceAudiNetworkMasterImplD0Ev=0x092116e4 _ZThn96_N29CPDeviceAudiNetworkMasterImplD1Ev=0x092117c4 _ZThn96_N29CPDeviceAudiNetworkMasterImplD0Ev=0x092116d8 */
#include "CHBTrace.h"
#include "CPDeviceAudiNetworkMasterImpl.h"

extern const CHBTraceInfo traceNetworkMaster __asm__("d_09d833c8");
CNetworkMasterDtcCollector *getDtcCollector(const char *name) __asm__("FUN_093bca1c");
int startDtcCollector(const char *name) __asm__("FUN_093bca00");
void releaseDtcCollector(CNetworkMasterDtcCollector *collector) __asm__("FUN_093bca48");
void notifyMostState(int state, const unsigned short *keys, int count, int reason, int flags) __asm__("FUN_09028664");
extern const char sCPDeviceAudiNetworkMasterImplBroadcastMMIStateState0x02X[] __asm__("s_099e28b4");
extern const char sCPDeviceAudiNetworkMasterImplBroadcastMMIStateOnMostSetMMIStateFailed[] __asm__("s_099e28f8");
extern const char sCPDeviceAudiNetworkMasterImplBroadcastSystemStateState0x02X[] __asm__("s_099e2944");
extern const char sCPDeviceAudiNetworkMasterImplBroadcastSystemStateOnMostSetSystemStateFailed[] __asm__("s_099e2988");
extern const char sCPDeviceAudiNetworkMasterImplMostCommunicationState0x02X[] __asm__("s_099e2a88");
extern const char sMOSTSubSystem[] __asm__("s_099e2ac8");
extern const char sFBlockKey[] __asm__("s_099e2b04");
extern const char sDataStateNotOk[] __asm__("s_099e2b14");
extern const char sStateNotOk[] __asm__("s_099e2b2c");
extern const char sOnOffDevCtrl[] __asm__("s_099e2ad8");
extern const char sNetworkMasterDtcCollector[] __asm__("s_099e2ae8");

enum { MaxKeys = 40 };

void CPDeviceAudiNetworkMasterImpl::broadcastMMIState(int state)
{
    CHBTrace trace(&traceNetworkMaster);
    trace.info(sCPDeviceAudiNetworkMasterImplBroadcastMMIStateState0x02X, (unsigned char)state);
    m_mmiState = state;
    CNetworkMasterProperty &property = m_device->m_mmiState;
    property.begin();
    if (!property.setMMIState(state)) {
        trace.info(sCPDeviceAudiNetworkMasterImplBroadcastMMIStateOnMostSetMMIStateFailed);
    } else if (connectionState() == 1) {
        property.setOk();
        property.clearPending();
        property.setNotify(1);
        property.send();
    }
}

void CPDeviceAudiNetworkMasterImpl::broadcastSystemState(int state)
{
    CHBTrace trace(&traceNetworkMaster);
    trace.info(sCPDeviceAudiNetworkMasterImplBroadcastSystemStateState0x02X, (unsigned char)state);
    m_systemState = state;
    CNetworkMasterProperty &property = m_device->m_systemState;
    property.begin();
    if (!property.setSystemState(state)) {
        trace.info(sCPDeviceAudiNetworkMasterImplBroadcastSystemStateOnMostSetSystemStateFailed);
    } else if (connectionState() == 1) {
        property.setOk();
        property.clearPending();
        property.setNotify(1);
        property.send();
    }
}

void CPDeviceAudiNetworkMasterImpl::onMostCommunicationState(const int &state, const int &dataState)
{
    CHBTrace trace(&traceNetworkMaster);
    trace.info(sCPDeviceAudiNetworkMasterImplMostCommunicationState0x02X, (unsigned char)state);
    if (dataState == 2) {
        switch (state) {
        case 1:
            notifyMostState(1, 0, 0, 0, 0);
            if (m_systemState != 255)
                broadcastSystemState(m_systemState);
            if (m_mmiState != 255)
                broadcastMMIState(m_mmiState);
            if (m_shutDownState != 255)
                broadcastShutDownState(m_shutDownState);
            break;
        case 0:
            notifyMostState(0, 0, 0, 0, 0);
            break;
        }
    }
}

CPDeviceAudiNetworkMasterImpl::~CPDeviceAudiNetworkMasterImpl()
{
    releaseDtcCollector(m_dtcCollector);
}

CPDeviceAudiNetworkMasterImpl::CPDeviceAudiNetworkMasterImpl(CNetworkMasterConfig *config)
    : CPDeviceAudiNetworkMaster(config),
      CSGOnOffClientBase((void *)sOnOffDevCtrl),
      CHBMOSTControlClientBase((void *)sMOSTSubSystem),
      CSGNetworkMasterDiagnosticsClientBase((void *)sMOSTSubSystem),
      m_device(config->m_device),
      m_systemState(255),
      m_mmiState(255),
      m_shutDownState(255)
{
    m_dtcCollector = getDtcCollector(sNetworkMasterDtcCollector);
    CHBMOSTControlClientBase::request(0xc0000001, true);
    CSGOnOffClientBase::request(0xc0000005, true);
    CSGOnOffClientBase::request(0xc0000004, true);
    CSGOnOffClientBase::request(0xc000000b, true);
    CSGNetworkMasterDiagnosticsClientBase::request(0xc0000002, true);
    CSGNetworkMasterDiagnosticsClientBase::request(0xc0000001, true);
    m_device->m_diagnosis.setRingBreakResult(1);
    m_device->m_diagnosis.setSystemStateResult(1);
    m_device->m_diagnosis.setConfigurationResult(0);
    startDtcCollector(sNetworkMasterDtcCollector);
}

int CPDeviceAudiNetworkMasterImpl::updateProperty(CNetworkMasterEvent *event)
{
    switch (event->m_functionId) {
    case 3360:
        return updateMMIState(event);
    case 3358:
        return updateSystemState(event);
    case 3363:
        return updateShutDownState(event);
    case 3327:
        return updateDiagnosis(event);
    }
}

static inline unsigned short valueOf(unsigned short value)
{
    return value;
}

void CPDeviceAudiNetworkMasterImpl::onFBlockKeys(int id, int state)
{
    CHBTrace trace(&traceNetworkMaster);
    if (state == 2) {
        CNetworkMasterDevice *registry = m_config->m_registry;
        int keyState = registry->m_fblockKeyState;
        const CFBlockKeyList &keys = CFBlockKeyList(registry->m_fblockKeys);
        if (keyState == 2) {
            unsigned short values[MaxKeys];
            int count = keys.count() > MaxKeys - 1 ? MaxKeys : keys.count();
            for (int i = 0; i < count; i++) {
                const unsigned short &key = keys[i].m_key;
                values[i] = valueOf(key);
                trace.info(sFBlockKey, values[i]);
            }
            notifyMostState(id, values, count, 0, 0);
        } else {
            trace.info(sDataStateNotOk);
        }
    } else {
        trace.info(sStateNotOk);
    }
}
