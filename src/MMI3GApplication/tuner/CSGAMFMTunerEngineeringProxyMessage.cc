/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CAMFMTunerEngineeringStatus {
public:
    CAMFMTunerEngineeringStatus &operator=(const CAMFMTunerEngineeringStatus &other) __asm__("FUN_08f6c884");

private:
    char m_0[32];
};

class CAMFMTunerSwitches {
public:
    CAMFMTunerSwitches &operator=(const CAMFMTunerSwitches &other) __asm__("FUN_08f6c92a");

private:
    char m_0[11];
};

class CSPHPersistenceData {
public:
    CSPHPersistenceData &operator=(const CSPHPersistenceData &other) __asm__("FUN_08444368");

private:
    char m_0[16];
};

class CHBMemoryStream {
public:
    CHBMemoryStream &operator=(const CHBMemoryStream &other) __asm__("FUN_0807d6b4");

private:
    char m_0[4];
};

class CSGAMFMTunerEngineeringProxyData {
public:
    const CAMFMTunerEngineeringStatus &status() const { return m_status; }
    const int &mode() const { return m_mode; }
    const char &tuner() const { return m_tuner; }
    const int &frequency() const { return m_frequency; }
    const char &device() const { return m_device; }
    const char &antenna() const { return m_antenna; }
    const char &band() const { return m_band; }
    const int &value212() const { return m_value212; }
    const int &value216() const { return m_value216; }
    const char &register220() const { return m_register220; }
    const int &value224() const { return m_value224; }
    const char &value228() const { return m_value228; }
    const CAMFMTunerSwitches &switches() const { return m_switches; }
    const int &value240() const { return m_value240; }
    const CSPHPersistenceData &data() const { return m_data; }
    const CHBMemoryStream &stream() const { return m_stream; }

private:
    CAMFMTunerEngineeringStatus m_status;
    int m_mode;
    char m_tuner;
    int m_frequency;
    char m_device;
    char m_antenna;
    char m_band;
    int m_value212;
    int m_value216;
    char m_register220;
    int m_value224;
    char m_value228;
    CAMFMTunerSwitches m_switches;
    int m_value240;
    CSPHPersistenceData m_data;
    CHBMemoryStream m_stream;
};

class CSGAMFMTunerEngineeringProxyMessage : public CHBProxyMessage {
public:
    const CSGAMFMTunerEngineeringProxyData &data() const { return m_data; }

private:
    CSGAMFMTunerEngineeringProxyData m_data;
};

class CSGAMFMTunerEngineeringProxy : public CHBProxy {
public:
    void handleMessage(const CSGAMFMTunerEngineeringProxyMessage &message) __asm__("FUN_08fae804");

private:
    CAMFMTunerEngineeringStatus m_status;
    int m_mode;
    char m_136[64];
    char m_tuner;
    int m_frequency;
    char m_device;
    char m_antenna;
    char m_band;
    int m_value212;
    int m_value216;
    char m_register220;
    int m_value224;
    char m_value228;
    CAMFMTunerSwitches m_switches;
    int m_value240;
    CSPHPersistenceData m_data;
    CHBMemoryStream m_stream;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09d78194");

void CSGAMFMTunerEngineeringProxy::handleMessage(const CSGAMFMTunerEngineeringProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned response = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_status = message.data().status();
                break;
            case 0xc0000001:
                m_mode = message.data().mode();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_tuner = message.data().tuner();
                break;
            case 0x80000001:
                m_frequency = message.data().frequency();
                break;
            case 0x80000002:
                m_device = message.data().device();
                m_antenna = message.data().antenna();
                break;
            case 0x80000003:
                m_device = message.data().device();
                m_band = message.data().band();
                break;
            case 0x80000004:
                m_device = message.data().device();
                m_value212 = message.data().value212();
                break;
            case 0x80000005:
                m_value216 = message.data().value216();
                break;
            case 0x80000006:
                m_register220 = message.data().register220();
                m_value224 = message.data().value224();
                break;
            case 0x80000007:
                m_value228 = message.data().value228();
                break;
            case 0x80000008:
                m_switches = message.data().switches();
                break;
            case 0x80000009:
                m_value240 = message.data().value240();
                break;
            case 0x8000000a:
                m_data = message.data().data();
                break;
            case 0x8000000b:
                m_stream = message.data().stream();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = requestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            response = mapped;
        }
        break;
    }
    }
    dispatch(response, id, type, message.m_sequence);
}
