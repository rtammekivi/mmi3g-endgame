/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9THBVectorI19TelPhonebookStorageE6resizeEiRKS0_=0x084bf800 _ZN9THBVectorI23CPhonebookStorageDeviceE6resizeEiRKS0_=0x0899fed4 _ZN23CPhonebookDeleteRequestC1Ev=0x09221914 */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d07854 __asm__("d_09d07854");
extern const CHBTraceInfo d_09d07848 __asm__("d_09d07848");
extern const CHBTraceInfo d_09d0783c __asm__("d_09d0783c");
extern const CHBTraceInfo d_09d07830 __asm__("d_09d07830");
extern const CHBTraceInfo d_09d07758 __asm__("d_09d07758");
extern const CHBTraceInfo d_09d076f8 __asm__("d_09d076f8");
extern const char s_0970b500[] __asm__("s_0970b500");
extern const char s_0970b524[] __asm__("s_0970b524");
extern const char s_0970b530[] __asm__("s_0970b530");
extern const char s_0970b534[] __asm__("s_0970b534");
extern const char s_0970b548[] __asm__("s_0970b548");
extern const char s_0970b584[] __asm__("s_0970b584");
extern const char s_0970b5ac[] __asm__("s_0970b5ac");
extern const char s_0970b5c0[] __asm__("s_0970b5c0");
extern const char s_0970b5d8[] __asm__("s_0970b5d8");
extern const char s_0970b5ec[] __asm__("s_0970b5ec");
extern const char s_0970b628[] __asm__("s_0970b628");
extern const char s_0970b650[] __asm__("s_0970b650");
extern const char s_0970b664[] __asm__("s_0970b664");
extern const char s_0970b698[] __asm__("s_0970b698");
extern const char s_0970b7b4[] __asm__("s_0970b7b4");
extern const char s_0970b814[] __asm__("s_0970b814");
extern const char s_0970b838[] __asm__("s_0970b838");
extern const char s_0970b85c[] __asm__("s_0970b85c");

void CPhonebookDownloadCtrlActionHandlerImpl::checkConnectionInfo()
{
    CHBTrace trace(&d_09d07854);
    int type = m_ctrl->getPhone()->getDeviceInfo().m_type;
    const CTelPhoneIdentity &identity = m_ctrl->getPhone()->getIdentity();
    int simIdValid = identity.m_simIdValidity == PHONEBOOK_DATA_VALID;
    int bdAddrValid = identity.m_bdAddrValidity == PHONEBOOK_DATA_VALID;
    int available;
    switch (type) {
    case 0:
    case 1:
        available = simIdValid;
        break;
    case 3:
        available = bdAddrValid;
        break;
    case 2:
        available = 0;
        if (bdAddrValid) {
            if (simIdValid)
                available = 1;
        }
        break;
    default:
        available = 1;
        break;
    }
    if (available)
        m_ctrl->getFSM().processEvent(PBEVENT_IDENTITY_AVAILABLE);
}

void CPhonebookDownloadCtrlActionHandlerImpl::getConnectionInfo()
{
    CHBTrace trace(&d_09d07848);
    CPhonebookConnectionInfo &info = m_ctrl->getConnectionInfo();
    m_ctrl->getFSM().m_storagesRequested = 0;
    CPhonebookDeleteRequest request;
    request.reset();
    m_ctrl->getFSM().getDeleteRequest() = request;
    CPhonebookBluetoothDevice *device = m_ctrl->getBluetooth().m_device;
    int validity = device->m_friendlyNameValidity;
    CHBString name(device->m_friendlyName);
    if (validity != PHONEBOOK_DATA_VALID) {
        trace.warning(s_0970b500);
        name = CHBString(s_0970b524) + m_ctrl->getPhone()->getIdentity().m_simId;
    }
    info.m_simId = m_ctrl->getPhone()->getIdentity().m_simId;
    if (info.m_simId == CHBString(s_0970b530))
        info.m_simId = m_ctrl->getPhone()->getIdentity().m_imsi;
    int type = m_ctrl->getPhone()->getDeviceInfo().m_type;
    CHBString bdAddr(s_0970b530);
    if (m_ctrl->getPhone()->getIdentity().m_bdAddrValidity)
        bdAddr = m_ctrl->getPhone()->getIdentity().m_bdAddr;
    switch (type) {
    case 0:
    case 1:
        info.m_bdAddr = CHBString(s_0970b534);
        info.m_name = name;
        break;
    case 3:
        info.m_simId = CHBString(s_0970b530);
    case 2:
        info.m_bdAddr = bdAddr;
        info.m_name = m_ctrl->getBluetooth().getName(bdAddr);
        break;
    case 4:
        trace.error(s_0970b548);
        info.m_bdAddr = CHBString(s_0970b534);
        info.m_name = name;
        break;
    default:
        trace.error(s_0970b584);
        info.m_bdAddr = CHBString(s_0970b534);
        info.m_name = name;
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(s_0970b5ac, info.m_bdAddr.c_str());
    if (trace.isEnabled(64))
        trace.debug(s_0970b5c0, info.m_simId.c_str());
    if (trace.isEnabled(64))
        trace.debug(s_0970b5d8, info.m_name.c_str());
    m_ctrl->getFSM().processEvent(PBEVENT_CONNECTION_INFO);
}

void CPhonebookDownloadCtrlActionHandlerImpl::notifyConnected()
{
    CHBTrace trace(&d_09d0783c);
    CPhonebookConnectionInfo &info = m_ctrl->getConnectionInfo();
    m_ctrl->getProfileManager().requestDeviceConnected(info.m_bdAddr, info.m_simId, info.m_name);
}

void CPhonebookDownloadCtrlActionHandlerImpl::notifyDisconnected()
{
    CHBTrace trace(&d_09d07830);
    CPhonebookConnectionInfo &info = m_ctrl->getConnectionInfo();
    m_ctrl->getAvailableStorages().removeAll();
    m_ctrl->getSupportedStorages().removeAll();
    m_ctrl->setClientBase(0);
    m_ctrl->getProtocols().clear();
    info.m_bdAddr = s_0970b530;
    info.m_simId = s_0970b530;
    info.m_name = s_0970b530;
    m_ctrl->getPhone()->m_callHistory.reset();
    m_ctrl->responseDownload(PBRESPONSE_ERROR);
    m_ctrl->responseAbort(PBRESPONSE_ERROR);
    m_ctrl->getProfileManager().requestDeviceDisconnected();
}

void CPhonebookDownloadCtrlActionHandlerImpl::checkAvailability()
{
    CHBTrace trace(&d_09d07758);
    if (!m_ctrl->getClient()) {
        trace.info(s_0970b5ec);
    } else {
    CPhonebookDeviceData *data = m_ctrl->getClient()->m_data;
    int validity = data->m_availabilityValidity;
    int availability = data->getAvailability();
    if (validity == PHONEBOOK_DATA_VALID) {
        switch (availability) {
        case PHONEBOOK_AVAILABLE:
            trace.info(s_0970b628);
            m_ctrl->getFSM().processEvent(PBEVENT_DEVICE_AVAILABLE);
            break;
        case PHONEBOOK_CACHE_AVAILABLE:
            trace.info(s_0970b650);
            m_ctrl->getFSM().processEvent(PBEVENT_CACHE_AVAILABLE);
            break;
        default:
            trace.info(s_0970b664);
            break;
        }
    } else {
        trace.info(s_0970b698);
    }
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::retestConnectionState()
{
    CHBTrace trace(&d_09d076f8);
    int nad = m_ctrl->getNad().getAvailability();
    int bluephone = m_ctrl->getBluephone().getAvailability();
    int both = bluephone && nad;
    if (both) {
        trace.error(s_0970b7b4);
        m_ctrl->getFSM().processEvent(PBEVENT_NOT_CONNECTED);
    } else if (bluephone) {
        trace.info(s_0970b814);
        m_ctrl->setClientBase(&m_ctrl->getBluephone());
        m_ctrl->getFSM().processEvent(PBEVENT_CONNECT);
    } else if (nad) {
        trace.info(s_0970b838);
        m_ctrl->setClientBase(&m_ctrl->getNad());
        m_ctrl->getFSM().processEvent(PBEVENT_CONNECT);
    } else {
        trace.info(s_0970b85c);
        m_ctrl->getFSM().processEvent(PBEVENT_NOT_CONNECTED);
    }
}
