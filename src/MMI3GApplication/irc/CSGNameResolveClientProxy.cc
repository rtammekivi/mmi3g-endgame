/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc840");

struct CNameResolveResponse0Value1 {
    CNameResolveResponse0Value1 &operator=(const CNameResolveResponse0Value1 &v) __asm__("FUN_08f7e658");
    char m_0[4];
};

class CSGNameResolveClientPayload {
public:
    const int &attribute0() const { return m_attribute0; }
    const int &response0_0() const { return m_response0_0; }
    const CNameResolveResponse0Value1 &response0_1() const { return m_response0_1; }

private:
    int m_attribute0;
    int m_response0_0;
    CNameResolveResponse0Value1 m_response0_1;
};

class CSGNameResolveClientProxyMessage : public CHBProxyMessage {
public:
    const CSGNameResolveClientPayload &payload() const { return m_payload; }

private:
    CSGNameResolveClientPayload m_payload;
};

class CSGNameResolveClientProxy : public CHBProxy {
public:
    void handleMessage(const CSGNameResolveClientProxyMessage &msg) __asm__("FUN_08472b5c");

private:
    int m_attribute0;
    char m_pad104[12];
    int m_response0_0;
    CNameResolveResponse0Value1 m_response0_1;
};

void CSGNameResolveClientProxy::handleMessage(const CSGNameResolveClientProxyMessage &msg)
{
    unsigned id = msg.m_id;
    unsigned type = msg.m_type;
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
            case 0x80000000:
                m_response0_0 = msg.payload().response0_0();
                m_response0_1 = msg.payload().response0_1();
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
