/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc954");

struct CVideoManagementAttribute1 {
    CVideoManagementAttribute1 &operator=(const CVideoManagementAttribute1 &v) __asm__("FUN_0847d2a0");
    char m_0[16];
};

class CSGVideoManagementPayload {
public:
    const int &attribute0() const { return m_attribute0; }
    const CVideoManagementAttribute1 &attribute1() const { return m_attribute1; }
    const unsigned char &response2_0() const { return m_response2_0; }
    const unsigned char &response2_1() const { return m_response2_1; }
    const int &response2_2() const { return m_response2_2; }
    const int &response2_3() const { return m_response2_3; }
    const int &response0_2() const { return m_response0_2; }
    const int &response3_2() const { return m_response3_2; }
    const int &response3_3() const { return m_response3_3; }
    const int &response3_4() const { return m_response3_4; }
    const int &response1_2() const { return m_response1_2; }

private:
    int m_attribute0;
    CVideoManagementAttribute1 m_attribute1;
    unsigned char m_response2_0;
    unsigned char m_response2_1;
    char m_pad22[2];
    int m_response2_2;
    int m_response2_3;
    int m_response0_2;
    int m_response3_2;
    int m_response3_3;
    int m_response3_4;
    int m_response1_2;
};

class CSGVideoManagementProxyMessage : public CHBProxyMessage {
public:
    const CSGVideoManagementPayload &payload() const { return m_payload; }

private:
    CSGVideoManagementPayload m_payload;
};

class CSGVideoManagementProxy : public CHBProxy {
public:
    void handleMessage(const CSGVideoManagementProxyMessage &msg) __asm__("FUN_0847e4ec");

private:
    int m_attribute0;
    CVideoManagementAttribute1 m_attribute1;
    char m_pad120[44];
    unsigned char m_response2_0;
    unsigned char m_response2_1;
    char m_pad166[2];
    int m_response2_2;
    int m_response2_3;
    int m_response0_2;
    int m_response3_2;
    int m_response3_3;
    int m_response3_4;
    int m_response1_2;
};

void CSGVideoManagementProxy::handleMessage(const CSGVideoManagementProxyMessage &msg)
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
            case 0xc0000001:
                m_attribute1 = msg.payload().attribute1();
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
            case 0x80000002:
                m_response2_0 = msg.payload().response2_0();
                m_response2_1 = msg.payload().response2_1();
                m_response2_2 = msg.payload().response2_2();
                m_response2_3 = msg.payload().response2_3();
                break;
            case 0x80000000:
                m_response2_0 = msg.payload().response2_0();
                m_response2_1 = msg.payload().response2_1();
                m_response0_2 = msg.payload().response0_2();
                m_response2_3 = msg.payload().response2_3();
                break;
            case 0x80000004:
                m_response2_0 = msg.payload().response2_0();
                m_response2_1 = msg.payload().response2_1();
                m_response2_3 = msg.payload().response2_3();
                break;
            case 0x80000003:
                m_response2_0 = msg.payload().response2_0();
                m_response2_1 = msg.payload().response2_1();
                m_response3_2 = msg.payload().response3_2();
                m_response3_3 = msg.payload().response3_3();
                m_response3_4 = msg.payload().response3_4();
                m_response2_3 = msg.payload().response2_3();
                break;
            case 0x80000001:
                m_response2_0 = msg.payload().response2_0();
                m_response2_1 = msg.payload().response2_1();
                m_response1_2 = msg.payload().response1_2();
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
