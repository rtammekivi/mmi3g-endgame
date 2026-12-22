/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc564");

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

class CSGMmeDBPayload {
public:
    const int &attribute0() const { return m_attribute0; }
    const int &response1() const { return m_response1; }
    const int &response0() const { return m_response0; }
    const int &response2() const { return m_response2; }
    const CHBString &response3() const { return m_response3; }

private:
    int m_attribute0;
    int m_response1;
    int m_response0;
    int m_response2;
    CHBString m_response3;
};

class CSGMmeDBProxyMessage : public CHBProxyMessage {
public:
    const CSGMmeDBPayload &payload() const { return m_payload; }

private:
    CSGMmeDBPayload m_payload;
};

class CSGMmeDBProxy : public CHBProxy {
public:
    void handleMessage(const CSGMmeDBProxyMessage &msg) __asm__("FUN_08456378");

private:
    int m_attribute0;
    char m_pad104[20];
    int m_response1;
    int m_response0;
    int m_response2;
    CHBString m_response3;
};

void CSGMmeDBProxy::handleMessage(const CSGMmeDBProxyMessage &msg)
{
    unsigned type = msg.m_type;
    unsigned id = msg.m_id;
    unsigned responseId = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = msg.interfaceVersion();
                break;
            case 0xc0000000:
                m_attribute0 = msg.payload().attribute0();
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
            case 0x80000001:
                m_response1 = msg.payload().response1();
                break;
            case 0x80000000:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000002:
                m_response2 = msg.payload().response2();
                break;
            case 0x80000003:
                m_response3 = msg.payload().response3();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned request = requestMap.m_responseIds[id];
        if (request < 0xc0000000) {
            setAttributeState(request, 1);
            responseId = request;
        }
        break;
    }
    }
    dispatch(responseId, id, type, msg.m_sequence);
}
