/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/eng */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 __movstrSI12_i4=0x0804d180 itoa=0x08049e18 _ZN14CBtAddressListC1ERKS_=0x085f9d0c _ZN14CBtAddressListD1Ev=0x085e00cc _ZN24CEngineeringRequestRangeD1Ev=0x081135f0 _ZN19CBtRemoteDeviceInfoC1ERKS_=0x085f9950 _ZN19CBtRemoteDeviceInfoD1Ev=0x085f9974 */
#include "CEngineeringAccessPresCtrl.h"

void hbBufferAppend(CHBList<char> *buffer, const unsigned char &value) __asm__("FUN_09079034");
extern "C" char *itoa(int value, char *buffer, int base);

extern const CHBTraceInfo deviceInfoTrace __asm__("d_09d04390");
extern const EngKey deviceInfoEvent __asm__("d_096d1af4");
extern const char unknownKey[] __asm__("s_096d18d0");
extern const char listFailed[] __asm__("s_096d1958");
extern const char noRemoteDevice[] __asm__("s_096d1840");
extern const char infoFailed[] __asm__("s_096d19e0");
extern const char linkFailed[] __asm__("s_096d1ab4");
extern const char addressOpen[] __asm__("s_096d1830");
extern const char addressSeparator[] __asm__("s_096d1834");
extern const char addressClose[] __asm__("s_096d1838");
extern const char listSeparator[] __asm__("s_096d183c");
extern const char notConnected[] __asm__("s_096d19c4");
extern const char versionFormat[] __asm__("s_096d1a6c");
extern const char wordFormat[] __asm__("s_096d1a78");
extern const char linkAcl[] __asm__("s_096d1a84");
extern const char linkSco[] __asm__("s_096d1a90");
extern const char linkEsco[] __asm__("s_096d1a9c");
extern const char linkUnknown[] __asm__("s_096d1aa8");
extern const char slotsFormat[] __asm__("s_096d1aac");

struct CBtAddress {
    char m_nap;
    char m_uap;
    char m_lap;
    static CBtAddress &assign(CBtAddress &to, const CBtAddress &from) __asm__("FUN_085f97d0");
};

struct CBtAddressList {
    int m_count;
    int m_capacity;
    CBtAddress *m_data;
    CBtAddress m_default;
    CBtAddressList(const CBtAddressList &other) __asm__("FUN_085f9d0c");
    ~CBtAddressList() __asm__("FUN_085e00cc");
    CBtAddress &at(int index) __asm__("FUN_0892511c");
    int count() const { return m_count; }
    CBtAddress &operator[](int index) { return at(index); }
};

struct CBtRemoteDeviceInfo {
    char m_address;
    unsigned char m_lmpVersion;
    unsigned char m_role;
    unsigned char m_encryption;
    short m_4;
    unsigned short m_manufacturer;
    unsigned short m_lmpSubversion;
    unsigned char m_mode;
    unsigned char m_linkType;
    unsigned char m_rssi;
    unsigned char m_quality;
    short m_14;
    unsigned short m_slots;
    short m_18;
    CHBString m_versionName;
    CHBString m_manufacturerName;
    CHBString m_subversionName;
    CHBString m_name;
    char m_lap;
    CBtRemoteDeviceInfo(const CBtRemoteDeviceInfo &other) __asm__("FUN_085f9950");
    ~CBtRemoteDeviceInfo() __asm__("FUN_085f9974");
};

struct CBtDebugProxy {
    char m_0[0x70];
    CBtAddressList m_devices;
    int m_result;
    CBtRemoteDeviceInfo m_info;
    const int &result() const { return m_result; }
    static void requestRemoteDeviceInfo(CBtDebugProxy *proxy, const CBtAddress &address) __asm__("FUN_090827ec");
};

struct CBtDebugEvent {
    char m_0[0x14];
    int m_source;
    int m_18;
    unsigned m_id;
};

struct CBtDebugListener {
    int m_0;
    int m_4;
    CBtDebugProxy *m_proxy;
};

struct CEngineeringRequestRange {
    int m_begin;
    int m_end;
    ~CEngineeringRequestRange() __asm__("FUN_081135f0");
    int begin() const { return m_begin; }
    int end() const { return m_end; }
};

class CEngineeringBtRequests : public CEngineeringPendingRequests {
public:
    CEngineeringRequestRange findAll(const EngKey &event) __asm__("FUN_08925270");
    EngRequest &at(int index) __asm__("FUN_089219bc");
    void remove(int index) __asm__("FUN_089256b0");
};

class CEngineeringAccessPresCtrlBtDebug : public CEngineeringAccessPresCtrlBase {
public:
    CEngineeringAccessPresCtrlBtDebug();
    void processEvent(const CBtDebugEvent &event) __asm__("FUN_089256c8");

private:
    CEngineeringBtRequests &pending() { return (CEngineeringBtRequests &)m_pending; }

    char m_pad[0x7c - sizeof(CEngineeringAccessPresCtrlBase)];
    CBtDebugListener m_bt;
    int m_88;
    CBtAddress m_infoDevice;
    CBtAddress m_linkDevice;
};

static inline bool equals(char expected, char actual)
{
    return actual == expected;
}

void CEngineeringAccessPresCtrlBtDebug::processEvent(const CBtDebugEvent &event)
{
    CHBTrace trace(&deviceInfoTrace);
    char number[4];
    int index;
    int i;
    int infoResult;
    int listResult;
    EngKey key = ((long long)event.m_source << 32) + event.m_id;
    switch (event.m_id) {
    case 0x80000001: {
        listResult = m_bt.m_proxy->result();
        CBtAddressList devices(m_bt.m_proxy->m_devices);
        m_status = ENG_OK;
        for (;;) {
            index = pending().find(key);
            if (index == -1)
                break;
            m_request = pending().at(index);
            pending().remove(index);
            if (listResult != 0) {
                trace.error(listFailed, listResult);
                abortRequest(m_request, ENG_TRANSACTION_FAILED);
                return;
            }
            switch (m_request.key) {
            case 0x180000:
                m_int = devices.count();
                sendInt(m_request.key);
                break;
            case 0x180001:
                m_string.truncate(0);
                for (i = 0; i < devices.count(); i++) {
                    m_string += addressOpen;
                    m_string += itoa((unsigned char)devices[i].m_lap, number, 10);
                    m_string += addressSeparator;
                    m_string += itoa((unsigned char)devices[i].m_nap, number, 10);
                    m_string += addressClose;
                    m_string += listSeparator;
                }
                m_string.truncate(m_string.length() - 2);
                sendString(m_request.key);
                break;
            case 0x180004:
            case 0x180005:
                if (devices.count() == 0) {
                    m_status = ENG_TRANSACTION_FAILED;
                    sendBuffer(m_request.key);
                    return;
                }
                if (devices.count() == 1) {
                    key = ((long long)(int)m_bt.m_proxy << 32) + deviceInfoEvent;
                    pending().insert(key, m_request);
                    CBtAddress::assign(m_linkDevice, devices[0]);
                    CBtDebugProxy::requestRemoteDeviceInfo(m_bt.m_proxy, devices[0]);
                    return;
                }
                for (i = 0; i < devices.count(); i++) {
                    if (devices[i].m_uap == 9) {
                        key = ((long long)(int)m_bt.m_proxy << 32) + deviceInfoEvent;
                        pending().insert(key, m_request);
                        CBtAddress::assign(m_linkDevice, devices[i]);
                        CBtDebugProxy::requestRemoteDeviceInfo(m_bt.m_proxy, devices[i]);
                        return;
                    }
                }
                trace.error(noRemoteDevice);
                m_status = ENG_TRANSACTION_FAILED;
                sendBuffer(m_request.key);
                break;
            default:
                trace.error(unknownKey, m_request.key);
                abortRequest(m_request, ENG_TRANSACTION_FAILED);
                break;
            }
        }
        break;
    }
    case 0x80000000: {
        infoResult = m_bt.m_proxy->result();
        CBtRemoteDeviceInfo info(m_bt.m_proxy->m_info);
        m_status = ENG_OK;
        for (;;) {
            CEngineeringRequestRange range = pending().findAll(key);
            index = -1;
            if (range.begin() == range.end())
                break;
            for (i = range.begin(); i < range.end(); i++) {
                m_request = pending().at(i);
                switch (m_request.key) {
                case 0x180003:
                    if (equals(m_infoDevice.m_nap, info.m_address) && equals(m_infoDevice.m_lap, info.m_lap))
                        index = i;
                    break;
                case 0x180004:
                case 0x180005:
                    if (equals(m_linkDevice.m_nap, info.m_address) && equals(m_linkDevice.m_lap, info.m_lap))
                        index = i;
                    break;
                default:
                    trace.error(unknownKey, m_request.key);
                    abortRequest(m_request, ENG_TRANSACTION_FAILED);
                    break;
                }
            }
            if (index == -1)
                break;
            m_request = pending().at(index);
            pending().remove(index);
            switch (m_request.key) {
            case 0x180003: {
                CHBString text;
                if (infoResult == 1) {
                    hbBufferAppend(&m_buffer, (signed char)m_infoDevice.m_lap);
                    hbBufferAppend(&m_buffer, (signed char)m_infoDevice.m_nap);
                    hbBufferAppend(&m_buffer, notConnected);
                    hbBufferAppend(&m_buffer, text);
                    hbBufferAppend(&m_buffer, text);
                    hbBufferAppend(&m_buffer, text);
                    hbBufferAppend(&m_buffer, text);
                    hbBufferAppend(&m_buffer, text);
                    hbBufferAppend(&m_buffer, (unsigned char)0);
                    hbBufferAppend(&m_buffer, (unsigned char)0);
                    hbBufferAppend(&m_buffer, (unsigned char)0);
                    hbBufferAppend(&m_buffer, (unsigned char)0);
                } else if (infoResult != 0) {
                    trace.error(infoFailed, infoResult);
                    m_status = ENG_TRANSACTION_FAILED;
                } else {
                    hbBufferAppend(&m_buffer, (signed char)m_infoDevice.m_lap);
                    hbBufferAppend(&m_buffer, (signed char)m_infoDevice.m_nap);
                    text.format(versionFormat, info.m_lmpVersion);
                    text += info.m_versionName;
                    hbBufferAppend(&m_buffer, text);
                    text.format(wordFormat, info.m_manufacturer);
                    text += info.m_manufacturerName;
                    hbBufferAppend(&m_buffer, text);
                    text.format(wordFormat, info.m_lmpSubversion);
                    text += info.m_subversionName;
                    hbBufferAppend(&m_buffer, text);
                    switch (info.m_linkType) {
                    case 1:
                        hbBufferAppend(&m_buffer, linkAcl);
                        break;
                    case 0:
                        hbBufferAppend(&m_buffer, linkSco);
                        break;
                    case 2:
                        hbBufferAppend(&m_buffer, linkEsco);
                        break;
                    default:
                        hbBufferAppend(&m_buffer, linkUnknown);
                        break;
                    }
                    text.format(slotsFormat, info.m_slots * 2);
                    hbBufferAppend(&m_buffer, text);
                    hbBufferAppend(&m_buffer, info.m_name);
                    hbBufferAppend(&m_buffer, info.m_encryption);
                    hbBufferAppend(&m_buffer, info.m_mode);
                    hbBufferAppend(&m_buffer, info.m_rssi);
                    hbBufferAppend(&m_buffer, info.m_quality);
                }
                sendBuffer(m_request.key);
                break;
            }
            case 0x180004:
                if (infoResult == 0) {
                    switch (info.m_linkType) {
                    case 1:
                        m_buffer.append((char)1);
                        break;
                    case 0:
                        m_buffer.append((char)2);
                        break;
                    case 2:
                        m_buffer.append((char)4);
                        break;
                    default:
                        m_buffer.append((char)0);
                        break;
                    }
                    m_buffer.append(info.m_lmpVersion);
                    m_buffer.append(info.m_role);
                    m_buffer.append(info.m_mode);
                } else {
                    trace.error(linkFailed, infoResult);
                    m_status = ENG_TRANSACTION_FAILED;
                }
                sendBuffer(m_request.key);
                break;
            case 0x180005:
                if (infoResult == 0) {
                    m_buffer.append((char)(info.m_manufacturer >> 8));
                    m_buffer.append((char)info.m_manufacturer);
                    m_buffer.append((char)(info.m_lmpSubversion >> 8));
                    m_buffer.append((char)info.m_lmpSubversion);
                    if (info.m_quality == 1)
                        m_buffer.append((char)1);
                    else if (info.m_quality > 1)
                        m_buffer.append((char)2);
                    else
                        m_buffer.append((char)0);
                } else {
                    trace.error(infoFailed, infoResult);
                    m_status = ENG_TRANSACTION_FAILED;
                }
                sendBuffer(m_request.key);
                break;
            default:
                trace.error(unknownKey, m_request.key);
                abortRequest(m_request, ENG_TRANSACTION_FAILED);
                break;
            }
        }
        break;
    }
    }
}
