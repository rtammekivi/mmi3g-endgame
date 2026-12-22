/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN12CStorageListC1Ev=0x084a2b38 _ZN12CStorageListD1Ev=0x084a2bac _ZN14CSmsReadResultC1ERKiRK11CSmsMessage=0x08972894 _ZN14CSmsReadResultD1Ev=0x089728cc _ZN27CSmsStoragePropertiesResultC1ERK12CStorageListRK10CIndexListS5_=0x08972808 _ZN27CSmsStoragePropertiesResultD1Ev=0x08972848 _ZN19CSmsIndexListResultC1ERK10CIndexList=0x08972980 _ZN19CSmsIndexListResultD1Ev=0x08972950 _ZN21CSmsStorageListResultC1ERK12CStorageList=0x08972a24 _ZN21CSmsStorageListResultD1Ev=0x089729f4 */
#include "CDeviceSmsClient.h"

extern const CHBTraceInfo traceUpdateMemoryState __asm__("d_09d05c94");
extern const CHBTraceInfo traceConnected __asm__("d_09d05d48");
extern const CHBTraceInfo traceDisconnected __asm__("d_09d05d3c");
extern const CHBTraceInfo traceResponseReadMessage __asm__("d_09d05cc4");
extern const CHBTraceInfo traceResponseCenterNumber __asm__("d_09d05c88");
extern const CHBTraceInfo traceResponseDownload __asm__("d_09d05cf4");
extern const CHBTraceInfo traceResponseStorageProperties __asm__("d_09d05d0c");
extern const CHBTraceInfo traceResponseIndices __asm__("d_09d05cdc");
extern const CHBTraceInfo traceSwitchStorages __asm__("d_09d05ce8");
extern const CHBTraceInfo traceResponseSupportedStorages __asm__("d_09d05d18");
extern const char sSmsMemstateFree[] __asm__("s_096eff24");
extern const char sSmsMemstateFull[] __asm__("s_096eff38");
extern const char sSmsMemstateUndefined[] __asm__("s_096eff4c");
extern const char sUndefinedMemstate[] __asm__("s_096eff64");
extern const char sSmsMemstateOverflow[] __asm__("s_096eff78");
extern const char sOutOfRange[] __asm__("s_096eff90");
extern const char sMemstateEnumOutOfRange[] __asm__("s_096effa0");
extern const char sOverflowIndicationMemstate[] __asm__("s_096effc8");
extern const char sSet[] __asm__("s_096effbc");
extern const char sCleared[] __asm__("s_096effc0");
extern const char sTriggerDeviceConnect[] __asm__("s_096effec");
extern const char sConnectIndicationWhileConnected[] __asm__("s_096f0004");
extern const char sSecondDeviceConnects[] __asm__("s_096f0028");
extern const char sTriggerDeviceDisconnect[] __asm__("s_096f0044");
extern const char sDevNotAvailableIndication[] __asm__("s_096f0060");
extern const char sDisconnectFromNotConnectedDevice[] __asm__("s_096f0080");
extern const char sResponseWithoutJob[] __asm__("s_096f00cc");
extern const char sReadSmFailed[] __asm__("s_096f00e4");
extern const char sReceivedCenterNumber[] __asm__("s_096f012c");
extern const char sReadingScaFailed[] __asm__("s_096f0148");
extern const char sText[] __asm__("s_096f0160");
extern const char sDownloadFinshedSuccessfully[] __asm__("s_096f019c");
extern const char sErrorExecutingGetStorageProperties[] __asm__("s_096f01bc");
extern const char sStorageSizeUsed[] __asm__("s_096f01e4");
extern const char sSwitchingDataForStorage[] __asm__("s_096f0200");
extern const char sErrorExecutingGetSupportedStorages[] __asm__("s_096f0220");
extern const char sStorageIsAvailable[] __asm__("s_096f0248");

void CDeviceSmsClient::updateMemoryState(const int &state, const int &valid)
{
    CHBTrace trace(&traceUpdateMemoryState);
    if (valid == 2) {
        CHBString name;
        bool overflow;
        switch (state) {
        case SMS_MEMSTATE_FREE:
            overflow = false;
            name = CHBString(sSmsMemstateFree);
            break;
        case SMS_MEMSTATE_FULL:
            overflow = false;
            name = CHBString(sSmsMemstateFull);
            break;
        case SMS_MEMSTATE_UNDEFINED:
            overflow = false;
            name = CHBString(sSmsMemstateUndefined);
            trace.info(sUndefinedMemstate);
            break;
        case SMS_MEMSTATE_OVERFLOW:
            overflow = true;
            name = CHBString(sSmsMemstateOverflow);
            break;
        default:
            overflow = true;
            name = CHBString(sOutOfRange);
            trace.error(sMemstateEnumOutOfRange);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sOverflowIndicationMemstate, overflow ? sSet : sCleared, name.c_str());
        m_controller->view()->setMemoryOverflow(overflow);
    }
}

void CDeviceSmsClient::connected()
{
    CHBTrace trace(&traceConnected);
    if (m_controller->device() == 0) {
        trace.info(sTriggerDeviceConnect);
        m_controller->setDevice(this);
        m_controller->fsm()->deviceConnected();
    } else if (m_controller->device() == this) {
        trace.warning(sConnectIndicationWhileConnected);
    } else {
        trace.error(sSecondDeviceConnects);
    }
}

void CDeviceSmsClient::disconnected()
{
    CHBTrace trace(&traceDisconnected);
    if (m_controller->device() == this) {
        trace.info(sTriggerDeviceDisconnect);
        m_controller->setDevice(0);
        m_controller->fsm()->deviceDisconnected();
    } else if (m_controller->device() == 0) {
        trace.info(sDevNotAvailableIndication);
    } else {
        trace.error(sDisconnectFromNotConnectedDevice);
    }
}

void CDeviceSmsClient::responseReadMessage(const int &error, const int &index, const CSmsMessage &message)
{
    CHBTrace trace(&traceResponseReadMessage);
    bool valid = error == 0;
    CSmsJob *job = m_controller->fsm()->job();
    if (job == 0) {
        trace.warning(sResponseWithoutJob);
        valid = false;
    }
    if (!valid) {
        if (job != 0) {
            trace.warning(sReadSmFailed, error);
            m_controller->fsm()->requestFailed();
        }
    } else {
        CSmsReadResult result(index, message);
        job->response(result);
        m_controller->fsm()->messageRead();
    }
}

void CDeviceSmsClient::responseCenterNumber(const CHBString &number, int, const int &error)
{
    CHBTrace trace(&traceResponseCenterNumber);
    if (error == 0) {
        if (trace.isEnabled(64))
            trace.debug(sReceivedCenterNumber, number.c_str());
        m_controller->fsm()->centerNumberReceived(number);
    } else {
        trace.warning(sReadingScaFailed, error);
        m_controller->fsm()->centerNumberReceived(sText);
    }
}

void CDeviceSmsClient::responseDownload(const int &error, const CErrorList &errors)
{
    CHBTrace trace(&traceResponseDownload);
    bool valid = error == 0;
    CSmsJob *job = m_controller->fsm()->job();
    for (int i = 0; valid && i < errors.count(); ++i)
        valid = errors[i] == 0;
    if (job == 0) {
        trace.warning(sResponseWithoutJob);
        valid = false;
    }
    if (!valid) {
        if (job != 0)
            m_controller->fsm()->requestFailed();
    } else {
        trace.info(sDownloadFinshedSuccessfully);
        m_controller->fsm()->downloadFinished();
    }
}

void CDeviceSmsClient::responseStorageProperties(const int &error, const CStorageList &storages,
                                                 const CIndexList &sizes, const CIndexList &used)
{
    CHBTrace trace(&traceResponseStorageProperties);
    if (error != 0) {
        trace.info(sErrorExecutingGetStorageProperties, error);
        m_controller->fsm()->requestFailed();
    } else {
        CSmsStoragePropertiesResult result(storages, sizes, used);
        if (m_controller->fsm()->job() == 0) {
            trace.warning(sResponseWithoutJob);
        } else {
            for (int i = 0; i < sizes.count(); ++i) {
                const int &size = sizes[i];
                int usedSize = used[i];
                trace.info(sStorageSizeUsed, i, size, usedSize);
            }
            m_controller->fsm()->job()->response(result);
            m_controller->fsm()->storagePropertiesReceived();
        }
    }
}

void CDeviceSmsClient::responseIndices(const int &error, const CIndexList &indices)
{
    CHBTrace trace(&traceResponseIndices);
    bool valid = error == 0;
    CSmsJob *job = m_controller->fsm()->job();
    if (job == 0) {
        trace.warning(sResponseWithoutJob);
        valid = false;
    }
    if (!valid) {
        if (job != 0)
            m_controller->fsm()->requestFailed();
    } else {
        m_controller->indices() = indices;
        CSmsIndexListResult result(indices);
        job->response(result);
        m_controller->fsm()->indicesReceived();
    }
}

void CDeviceSmsClient::switchStorages(const CStorageList &storages)
{
    CHBTrace trace(&traceSwitchStorages);
    for (int i = 0; i < storages.count(); ++i)
        trace.info(sSwitchingDataForStorage, storages[i]);
    m_controller->storageSwitch()->switchStorages(storages);
    requestSwitchStorages(storages);
}

void CDeviceSmsClient::responseSupportedStorages(const int &error, const CStorageList &storages)
{
    CHBTrace trace(&traceResponseSupportedStorages);
    if (error != 0) {
        trace.info(sErrorExecutingGetSupportedStorages, error);
        m_controller->fsm()->requestFailed();
    } else {
        CStorageList supported;
        for (int i = 0; i < storages.count(); ++i) {
            trace.info(sStorageIsAvailable, storages[i]);
            if (m_storages.indexOf(storages[i]) != -1)
                supported.append(storages[i]);
        }
        CSmsStorageListResult result(supported);
        if (m_controller->fsm()->job() == 0) {
            trace.warning(sResponseWithoutJob);
        } else {
            m_controller->fsm()->job()->response(result);
            m_controller->fsm()->storagesReceived();
        }
    }
}
