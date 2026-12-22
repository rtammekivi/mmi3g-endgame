/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CHDTunerQuality {
public:
    CHDTunerQuality &operator=(const CHDTunerQuality &other) __asm__("FUN_08f6c4fe");

private:
    char m_0[32];
};

class CHDTunerTestMode {
public:
    CHDTunerTestMode &operator=(const CHDTunerTestMode &other) __asm__("FUN_08f6c41e");

private:
    char m_0[4];
};

class CSGHDTunerEngineeringProxyData {
public:
    const CHDTunerQuality &quality() const { return m_quality; }
    const CHDTunerTestMode &testMode() const { return m_testMode; }

private:
    CHDTunerQuality m_quality;
    CHDTunerTestMode m_testMode;
};

class CSGHDTunerEngineeringProxyMessage : public CHBProxyMessage {
public:
    const CSGHDTunerEngineeringProxyData &data() const { return m_data; }

private:
    CSGHDTunerEngineeringProxyData m_data;
};

class CSGHDTunerEngineeringProxy : public CHBProxy {
public:
    void handleMessage(const CSGHDTunerEngineeringProxyMessage &message) __asm__("FUN_08fad3c4");

private:
    CHDTunerQuality m_quality;
    char m_132[8];
    CHDTunerTestMode m_testMode;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09d7813c");

void CSGHDTunerEngineeringProxy::handleMessage(const CSGHDTunerEngineeringProxyMessage &message)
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
                m_quality = message.data().quality();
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
                m_testMode = message.data().testMode();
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
