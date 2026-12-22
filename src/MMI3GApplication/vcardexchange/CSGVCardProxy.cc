/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  */
#pragma interface

#include "CHBString.h"
#include "CHBProxy.h"

extern const CHBProxyRequestMap vCardRequests __asm__("d_09d7cc2c");

class CSGVCardMessage : public CHBProxyMessage {
public:
    struct {
        const int &value56() const { return m_value56; }
        const int &value60() const { return m_value60; }
        const int &value64() const { return m_value64; }
        const int &value68() const { return m_value68; }
        const int &value72() const { return m_value72; }
        const int &value76() const { return m_value76; }
        const int &value80() const { return m_value80; }
        const int &value84() const { return m_value84; }
        int m_value56;
        int m_value60;
        int m_value64;
        int m_value68;
        int m_value72;
        int m_value76;
        int m_value80;
        int m_value84;
    } m_data;
};

class CSGVCardProxy : public CHBProxy {
public:
    void handleMessage(const CSGVCardMessage &message) __asm__("FUN_08fde34c");

private:
    char m_100[32];
    int m_value132;
    int m_value136;
    int m_value140;
    int m_value144;
    int m_value148;
    int m_value152;
    int m_value156;
    int m_value160;
};

void CSGVCardProxy::handleMessage(const CSGVCardMessage &message)
{
    unsigned id = message.m_id;
    unsigned key = id;
    unsigned type = message.m_type;
    int isValid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        isValid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0x80000000:
                m_value132 = message.m_data.value56();
                break;
            case 0x80000001:
                m_value132 = message.m_data.value56();
                m_value136 = message.m_data.value60();
                break;
            case 0x80000002:
                m_value140 = message.m_data.value64();
                break;
            case 0x80000003:
                m_value144 = message.m_data.value68();
                m_value148 = message.m_data.value72();
                m_value152 = message.m_data.value76();
                break;
            case 0x80000004:
                m_value156 = message.m_data.value80();
                break;
            case 0x80000005:
                m_value160 = message.m_data.value84();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned responseId = vCardRequests.m_responseIds[id];
        if (responseId < 0xc0000000) {
            setAttributeState(responseId, 1);
            key = responseId;
        }
        break;
    }
    }
    dispatch(key, id, type, message.m_sequence);
}
