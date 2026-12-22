/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicphonebookListenerC2Ev=0x089db47c _ZN12CHBSemaphoreC1Eii=0x08084800 _ZTV29CtemicphonebookmostdeviceCtrl=0x09724114 _ZN29CtemicphonebookmostdeviceCtrlC1EPKciPv=0x089dcf14 */
#include "CtemicphonebookmostdeviceCtrl.h"

extern const char onCommandCalled[] __asm__("s_097241c0");
extern const char unknownFunction[] __asm__("s_09724208");
extern const char setAvailability[] __asm__("s_09724288");
extern const char getInformationCalled[] __asm__("s_097242e4");
extern const char getMemoryUsageCalled[] __asm__("s_09724320");
extern const char unknownCategory[] __asm__("s_0972435c");
extern const char eventAvailabilityCalled[] __asm__("s_097246e0");
extern const char getPropertiesFailed[] __asm__("s_09724720");
extern const char availabilityNoApi[] __asm__("s_09724778");
extern const char availabilityUnknown[] __asm__("s_097247b8");
extern const char constructorCalled[] __asm__("s_09724ae4");

CtemicphonebookmostdeviceCtrl::CtemicphonebookmostdeviceCtrl(const char *name, int instance, void *context)
    : CMostSubSystem(name), m_fblock(fblock(instance, this, 0)), m_context(context), m_downloading(0), m_type(0), m_last(0), m_receiver(0), m_downloaded(0), m_available(0), m_semaphore(1, 0), m_position(0), m_typeCount(0)
{
    CPhonebookInformationProperty &information = m_fblock->information;
    CPhonebookMemoryUsageProperty &memoryUsage = m_fblock->memoryUsage;
    CPhonebookCapabilitiesProperty &capabilities = m_fblock->capabilities;
    CHBTrace trace(&phonebookTrace);
    trace.info(constructorCalled);
    m_fblock->registerClient(this);
    unsigned short id;
    for (unsigned char i = 0; i < 7; i++) {
        unsigned char storage;
        unsigned char group;
        switch (i) {
        case 1:
            id = 0x400;
            storage = 0;
            group = 0;
            break;
        case 2:
            id = 0x410;
            storage = 1;
            group = 0;
            break;
        case 4:
            id = 0x430;
            storage = 2;
            group = 0;
            break;
        case 3:
            id = 0x420;
            storage = 3;
            group = 0;
            break;
        case 5:
            id = 0x500;
            storage = 0;
            group = 1;
            break;
        case 6:
            id = 0x600;
            storage = 0;
            group = 2;
            break;
        case 0:
            id = 0x700;
            storage = 0;
            group = 3;
            break;
        }
        information.setStorage(i, storage);
        information.setId(i, id);
        information.setName(i, CHBString());
        information.setNameCoding(i, 0);
        information.setAccess(i, 0);
        information.setAvailable(i, 0);
        information.setGroup(i, group);
    }
    information.resize(7);
    information.notify(12, -1, -1);
    for (unsigned char i = 0; i < 7; i++) {
        switch (i) {
        case 1:
            id = 0x400;
            break;
        case 2:
            id = 0x410;
            break;
        case 4:
            id = 0x430;
            break;
        case 3:
            id = 0x420;
            break;
        case 5:
            id = 0x500;
            break;
        case 6:
            id = 0x600;
            break;
        case 0:
            id = 0x700;
            break;
        }
        memoryUsage.setId(i, id);
        memoryUsage.setTotal(i, 0);
        memoryUsage.setUsed(i, 0);
    }
    memoryUsage.resize(7);
    memoryUsage.notify(12, -1, -1);
    capabilities.setSearch(0);
    capabilities.setSort(0);
    capabilities.setDownload(1);
    capabilities.setEdit(0);
    capabilities.send();
}

int CtemicphonebookmostdeviceCtrl::onCommand(void *api, const CMostMessage &msg)
{
    int handled = 1;
    CHBTrace trace(&phonebookTrace);
    CtemicphonebookPlatform *platform = static_cast<CtemicphonebookPlatform *>(api);
    trace.info(onCommandCalled, msg.m_functionId);
    switch (msg.m_functionId) {
    case 0x204:
        onGetInformation(platform, msg);
        break;
    case 0x205:
        onGetMemoryUsage(platform, msg);
        break;
    default:
        trace.error(unknownFunction);
        handled = 0;
        break;
    }
    return handled;
}

CMostPayload CtemicphonebookmostdeviceCtrl::getErrorInfo(int result)
{
    CMostPayload payload;
    if (result != 1)
        payload << 16;
    return payload;
}

void CtemicphonebookmostdeviceCtrl::setPhoneBookAvailabilty(int available)
{
    unsigned char i = 0;
    CPhonebookInformationProperty &property = m_fblock->information;
    unsigned char count = property.count();
    CHBTrace trace(&phonebookTrace);
    trace.info(setAvailability);
    m_available = available;
    for (; i < count; i++)
        property.setAvailable(i, m_available);
    property.notify(12, -1, -1);
}

void CtemicphonebookmostdeviceCtrl::onGetInformation(CtemicphonebookPlatform *api, const CMostMessage &msg)
{
    int error = 0;
    int opType = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    CPhonebookInformationProperty &property = m_fblock->information;
    CHBTrace trace(&phonebookTrace);
    trace.info(getInformationCalled);
    switch (opType) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetStorageTypes(&handle)) {
            error = 32;
            payload = getErrorInfo(5);
        }
        break;
    case 18:
        property.setReceiver(msg.m_sender);
        property.send();
        break;
    default:
        payload << opType;
        error = 4;
        break;
    }
    if (error) {
        property.setOpType(error);
        property.setPayload(payload);
        property.setReceiver(msg.m_sender);
        property.send();
    } else {
        property.setPending(0);
    }
}

void CtemicphonebookmostdeviceCtrl::onGetMemoryUsage(CtemicphonebookPlatform *api, const CMostMessage &msg)
{
    int error = 0;
    int opType = msg.m_opType;
    CMostPayload payload;
    CPhonebookMemoryUsageProperty &property = m_fblock->memoryUsage;
    CHBTrace trace(&phonebookTrace);
    trace.info(getMemoryUsageCalled);
    switch (opType) {
    case 1:
        if (!m_downloading) {
            m_downloading = 1;
            m_semaphore.wait(-1);
            m_receiver = msg.m_sender;
            m_semaphore.post();
            if (!api->onDownloadTelephoneBooks(0, m_typeCount, m_types)) {
                error = 32;
                payload = getErrorInfo(5);
            }
        }
        break;
    case 16:
    case 17:
        break;
    case 18:
        property.setReceiver(msg.m_sender);
        property.send();
        break;
    default:
        payload << opType;
        error = 4;
        break;
    }
    if (error) {
        m_downloading = 0;
        property.setOpType(error);
        property.setPayload(payload);
        property.setReceiver(msg.m_sender);
        property.send();
    } else {
        property.setPending(0);
    }
}

int CtemicphonebookmostdeviceCtrl::getTelNumberType(int category)
{
    CHBTrace trace(&phonebookTrace);
    int type;
    switch (category) {
    case 0:
        type = 0x80;
        break;
    case 1:
        type = 0x8;
        break;
    case 2:
        type = 0x20;
        break;
    case 3:
        type = 0x21;
        break;
    case 4:
        type = 0x22;
        break;
    case 5:
        type = 0x23;
        break;
    case 6:
        type = 0x24;
        break;
    case 7:
        type = 0x25;
        break;
    case 8:
        type = 0x26;
        break;
    case 9:
        type = 0x28;
        break;
    case 10:
        type = 0x29;
        break;
    case 11:
        type = 0x2a;
        break;
    case 12:
        type = 0x2b;
        break;
    case 13:
        type = 0x2c;
        break;
    case 14:
        type = 0x2d;
        break;
    case 15:
        type = 0x2e;
        break;
    case 16:
        type = 0x30;
        break;
    case 17:
        type = 0x31;
        break;
    case 18:
        type = 0x32;
        break;
    case 19:
        type = 0x33;
        break;
    case 20:
        type = 0x34;
        break;
    case 21:
        type = 0x35;
        break;
    case 22:
        type = 0x36;
        break;
    case 23:
        type = 0x40;
        break;
    case 24:
        type = 0x80;
        break;
    case 25:
        type = 0x81;
        break;
    case 26:
        type = 0x82;
        break;
    case 27:
        type = 0x84;
        break;
    case 28:
        type = 0x88;
        break;
    case 29:
        type = 0x90;
        break;
    case 30:
        type = 0xa0;
        break;
    case 31:
        type = 0xc0;
        break;
    case 32:
        type = 0x8c;
        break;
    case 33:
        type = 0xc4;
        break;
    case 34:
        type = 0xc8;
        break;
    case 35:
        type = 0xcc;
        break;
    case 36:
        type = 0xd0;
        break;
    case 37:
        type = 0xe0;
        break;
    case 38:
        type = 0x85;
        break;
    case 39:
        type = 0x89;
        break;
    case 40:
        type = 0x8d;
        break;
    case 41:
        type = 0xa1;
        break;
    case 42:
        type = 0x91;
        break;
    case 43:
        type = 0xc1;
        break;
    case 44:
        type = 0xc5;
        break;
    case 45:
        type = 0xcd;
        break;
    case 46:
        type = 0xc9;
        break;
    case 47:
        type = 0xd1;
        break;
    case 48:
        type = 0xe1;
        break;
    case 49:
        type = 0x86;
        break;
    case 50:
        type = 0x8a;
        break;
    case 51:
        type = 0x8e;
        break;
    case 52:
        type = 0x92;
        break;
    case 53:
        type = 0xa2;
        break;
    case 54:
        type = 0xc2;
        break;
    case 55:
        type = 0xc6;
        break;
    case 56:
        type = 0xca;
        break;
    case 57:
        type = 0xce;
        break;
    case 58:
        type = 0xd2;
        break;
    case 59:
        type = 0xe2;
        break;
    default:
        type = 0x80;
        trace.error(unknownCategory);
        break;
    }
    return type;
}

int CtemicphonebookmostdeviceCtrl::EventAvailability(int state)
{
    int handled = 0;
    CtemicphonebookPlatform *api = platform();
    CHBTrace trace(&phonebookTrace);
    trace.info(eventAvailabilityCalled);
    if (state == 0) {
        m_available = 1;
        if (api) {
            if (!api->onGetStorageTypes(0))
                trace.error(getPropertiesFailed);
        } else {
            trace.error(availabilityNoApi);
        }
    } else if (state == 1) {
        setPhoneBookAvailabilty(0);
        m_typeCount = 0;
    } else {
        trace.error(availabilityUnknown);
        setPhoneBookAvailabilty(0);
        m_typeCount = 0;
    }
    return handled;
}
