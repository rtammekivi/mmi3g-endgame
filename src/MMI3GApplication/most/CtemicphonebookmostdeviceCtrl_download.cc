/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicphonebookListenerC2Ev=0x089db47c _ZN12CHBSemaphoreC1Eii=0x08084800 _ZTV29CtemicphonebookmostdeviceCtrl=0x09724114 _ZN29CtemicphonebookmostdeviceCtrlC1EPKciPv=0x089dcf14 */
#include "CtemicphonebookmostdeviceCtrl.h"

extern const char invalidType[] __asm__("s_09724578");
extern const char storageTypesReceived[] __asm__("s_09724800");
extern const char downloadCalled[] __asm__("s_09724850");
extern const char downloadPropertiesFailed[] __asm__("s_09724894");
extern const char downloadError[] __asm__("s_097248f0");
extern const char startEntriesFailed[] __asm__("s_0972493c");
extern const char phonebooksEmpty[] __asm__("s_09724998");

void CtemicphonebookmostdeviceCtrl::clearEntries()
{
    CPhonebookEntriesProperty &type700 = m_fblock->type700;
    CPhonebookEntriesProperty &type400 = m_fblock->type400;
    CPhonebookEntriesProperty &type410 = m_fblock->type410;
    CPhonebookEntriesProperty &type420 = m_fblock->type420;
    CPhonebookEntriesProperty &type500 = m_fblock->type500;
    CPhonebookEntriesProperty &type430 = m_fblock->type430;
    CPhonebookEntriesProperty &type600 = m_fblock->type600;
    CHBTrace trace(&phonebookTrace);
    CMostRange type700Rows = type700.range(0, 0xffff);
    type700.deleteRows(type700Rows, 1);
    type700.send();
    CMostRange type400Rows = type400.range(0, 0xffff);
    type400.deleteRows(type400Rows, 1);
    type400.send();
    CMostRange type420Rows = type420.range(0, 0xffff);
    type420.deleteRows(type420Rows, 1);
    type420.send();
    CMostRange type430Rows = type430.range(0, 0xffff);
    type430.deleteRows(type430Rows, 1);
    type430.send();
    CMostRange type410Rows = type410.range(0, 0xffff);
    type410.deleteRows(type410Rows, 1);
    type410.send();
    CMostRange type500Rows = type500.range(0, 0xffff);
    type500.deleteRows(type500Rows, 1);
    type500.send();
    CMostRange type600Rows = type600.range(0, 0xffff);
    type600.deleteRows(type600Rows, 1);
    type600.send();
}

int CtemicphonebookmostdeviceCtrl::startDownload(CtemicphonebookPlatform *api)
{
    int type = 0;
    int started = 1;
    CHBTrace trace(&phonebookTrace);
    m_position = 0;
    m_last = 0;
    m_downloaded = 0;
    clearEntries();
    unsigned count = 0;
    for (unsigned char i = 0; ((i < 7) & (count == 0)) != 0; i++) {
        count = m_used[i];
        m_type = i;
    }
    switch (m_type) {
    case 1:
        type = 0;
        break;
    case 0:
        type = 5;
        break;
    case 2:
        type = 2;
        break;
    case 3:
        type = 3;
        break;
    case 4:
        type = 4;
        break;
    default:
        trace.error(invalidType);
        type = 0;
        break;
    }
    if (count > 10)
        m_last = 10;
    else
        m_last = count;
    if (m_last) {
        if (!api->onGetTelephoneBookEntries(0, type, 1, m_last)) {
            trace.error(startEntriesFailed);
            started = 0;
        }
    } else {
        trace.error(phonebooksEmpty);
        started = 0;
    }
    return started;
}

int CtemicphonebookmostdeviceCtrl::RespGetStorageTypes(int result, unsigned count, const int *types, CHBDeviceInfoData *info)
{
    CPhonebookInformationProperty &property = m_fblock->information;
    const CMostMessage *msg = 0;
    CMostPayload payload;
    CHBTrace trace(&phonebookTrace);
    m_typeCount = 0;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int error = mapResult(result);
    if (error) {
        property.setOpType(error);
        payload = getErrorInfo(result);
        property.setPayload(payload);
    } else {
        property.setPending(error);
        while (m_typeCount < count && ((m_typeCount < 7) & (types != 0)) != 0) {
            m_types[m_typeCount] = types[m_typeCount];
            int index;
            switch (m_types[m_typeCount]) {
            case 0:
                index = 1;
                break;
            case 5:
                index = 0;
                break;
            case 2:
                index = 2;
                break;
            case 4:
                index = 4;
                break;
            case 3:
                index = 3;
                break;
            default:
                index = 255;
                break;
            }
            if (index != 255)
                property.setAvailable(index, 1);
            m_typeCount++;
        }
        trace.info(storageTypesReceived, m_typeCount);
    }
    if (m_typeCount == 0)
        setPhoneBookAvailabilty(0);
    if (msg)
        property.setReceiver(msg->m_sender);
    property.notify(12, -1, -1);
    return 0;
}

int CtemicphonebookmostdeviceCtrl::RespDownloadTelephoneBooks(int result)
{
    CPhonebookMemoryUsageProperty &property = m_fblock->memoryUsage;
    CtemicphonebookPlatform *api = platform();
    CMostPayload payload;
    CHBTrace trace(&phonebookTrace);
    trace.info(downloadCalled);
    int error = mapResult(result);
    if (error == 0) {
        unsigned char i = 0;
        if (m_downloading)
            i = 0;
        property.setPending(i);
        for (; i < 7; i++) {
            m_total[i] = 0;
            m_used[i] = 0;
        }
        if (!api->onGetTelephoneBookProperties(0, m_typeCount, m_types)) {
            trace.error(downloadPropertiesFailed);
            error = 32;
            payload = getErrorInfo(5);
        }
    } else {
        trace.error(downloadError);
        m_downloading = 0;
        property.setOpType(error);
        payload = getErrorInfo(result);
        property.setPayload(payload);
    }
    if (error) {
        m_downloading = 0;
        property.setOpType(error);
        property.setPayload(payload);
        property.setReceiver(m_receiver);
        property.send();
    }
    return 0;
}
