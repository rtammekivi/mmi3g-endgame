/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc474");

struct CGDTCPAttribute0 {
    CGDTCPAttribute0 &operator=(const CGDTCPAttribute0 &v) __asm__("FUN_0844f830");
    char m_0[8];
};

struct CGDTCPResponse3Value5 {
    CGDTCPResponse3Value5 &operator=(const CGDTCPResponse3Value5 &v) __asm__("FUN_0807d6b4");
    char m_0[24];
};

class CGDTCPPayload {
public:
    const CGDTCPAttribute0 &attribute0() const { return m_attribute0; }
    const int &response0() const { return m_response0; }
    const unsigned char &response1_0() const { return m_response1_0; }
    const unsigned char &response1_1() const { return m_response1_1; }
    const unsigned char &response1_2() const { return m_response1_2; }
    const unsigned char &response1_3() const { return m_response1_3; }
    const unsigned char &response3_4() const { return m_response3_4; }
    const CGDTCPResponse3Value5 &response3_5() const { return m_response3_5; }
    const unsigned char &response5_2() const { return m_response5_2; }
    const unsigned char &response5_5() const { return m_response5_5; }
    const int &response9_5() const { return m_response9_5; }

private:
    CGDTCPAttribute0 m_attribute0;
    int m_response0;
    unsigned char m_response1_0;
    unsigned char m_response1_1;
    unsigned char m_response1_2;
    unsigned char m_response1_3;
    unsigned char m_response3_4;
    char m_pad17[3];
    CGDTCPResponse3Value5 m_response3_5;
    unsigned char m_response5_2;
    unsigned char m_response5_5;
    char m_pad46[2];
    int m_response9_5;
};

class CGDTCPProxyMessage : public CHBProxyMessage {
public:
    const CGDTCPPayload &payload() const { return m_payload; }

private:
    CGDTCPPayload m_payload;
};

class CGDTCPProxy : public CHBProxy {
public:
    void handleMessage(const CGDTCPProxyMessage &msg) __asm__("FUN_08451574");

private:
    CGDTCPAttribute0 m_attribute0;
    char m_pad108[44];
    int m_response0;
    unsigned char m_response1_0;
    unsigned char m_response1_1;
    unsigned char m_response1_2;
    unsigned char m_response1_3;
    unsigned char m_response3_4;
    char m_pad161[3];
    CGDTCPResponse3Value5 m_response3_5;
    unsigned char m_response5_2;
    unsigned char m_response5_5;
    char m_pad190[2];
    int m_response9_5;
};

void CGDTCPProxy::handleMessage(const CGDTCPProxyMessage &msg)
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
            case 0x80000000:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000001:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                break;
            case 0x80000002:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                break;
            case 0x80000003:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                m_response3_4 = msg.payload().response3_4();
                m_response3_5 = msg.payload().response3_5();
                break;
            case 0x80000004:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                break;
            case 0x80000005:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response5_2 = msg.payload().response5_2();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                m_response5_5 = msg.payload().response5_5();
                break;
            case 0x80000006:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response5_2 = msg.payload().response5_2();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                m_response5_5 = msg.payload().response5_5();
                break;
            case 0x80000008:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response5_2 = msg.payload().response5_2();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                m_response5_5 = msg.payload().response5_5();
                m_response3_4 = msg.payload().response3_4();
                m_response3_5 = msg.payload().response3_5();
                break;
            case 0x80000007:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response5_2 = msg.payload().response5_2();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                m_response5_5 = msg.payload().response5_5();
                break;
            case 0x80000009:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response5_2 = msg.payload().response5_2();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                m_response9_5 = msg.payload().response9_5();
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
