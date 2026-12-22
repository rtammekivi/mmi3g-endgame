/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc6f4");

struct CMmeAttribute0 {
    CMmeAttribute0 &operator=(const CMmeAttribute0 &v) __asm__("FUN_08464d0c");
    char m_0[36];
};

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

struct CMmeResponse1Value5 {
    char m_0[28];
};

class CSGMmePayload {
public:
    const int &attribute1() const { return m_attribute1; }
    const CMmeAttribute0 &attribute0() const { return m_attribute0; }
    const int &attribute4() const { return m_attribute4; }
    const CHBString &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }
    const int &response1_0() const { return m_response1_0; }
    const long long &response1_1() const { return m_response1_1; }
    const int &response1_2() const { return m_response1_2; }
    const int &response1_3() const { return m_response1_3; }
    const int &response1_4() const { return m_response1_4; }
    const CMmeResponse1Value5 &response1_5() const { return m_response1_5; }
    const int &response0_0() const { return m_response0_0; }
    const int &response0_1() const { return m_response0_1; }
    const long long &response0_2() const { return m_response0_2; }
    const long long &response2() const { return m_response2; }
    const int &response4_0() const { return m_response4_0; }
    const long long &response4_2() const { return m_response4_2; }
    const int &response4_3() const { return m_response4_3; }
    const int &response4_4() const { return m_response4_4; }
    const int &response4_5() const { return m_response4_5; }

private:
    int m_attribute1;
    CMmeAttribute0 m_attribute0;
    int m_attribute4;
    CHBString m_attribute2;
    int m_attribute3;
    int m_response1_0;
    long long m_response1_1;
    int m_response1_2;
    int m_response1_3;
    int m_response1_4;
    CMmeResponse1Value5 m_response1_5;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    long long m_response2;
    int m_response4_0;
    long long m_response4_2;
    int m_response4_3;
    int m_response4_4;
    int m_response4_5;
};

class CSGMmeProxyMessage : public CHBProxyMessage {
public:
    const CSGMmePayload &payload() const { return m_payload; }

private:
    CSGMmePayload m_payload;
};

class CSGMmeProxy : public CHBProxy {
public:
    void handleMessage(const CSGMmeProxyMessage &msg) __asm__("FUN_08466204");

private:
    int m_attribute1;
    CMmeAttribute0 m_attribute0;
    int m_attribute4;
    CHBString m_attribute2;
    int m_attribute3;
    char m_pad152[80];
    int m_response1_0;
    long long m_response1_1;
    int m_response1_2;
    int m_response1_3;
    int m_response1_4;
    CMmeResponse1Value5 m_response1_5;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    long long m_response2;
    int m_response4_0;
    long long m_response4_2;
    int m_response4_3;
    int m_response4_4;
    int m_response4_5;
};

void CSGMmeProxy::handleMessage(const CSGMmeProxyMessage &msg)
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
            case 0xc0000001:
                m_attribute1 = msg.payload().attribute1();
                break;
            case 0xc0000000:
                m_attribute0 = msg.payload().attribute0();
                break;
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc0000002:
                m_attribute2 = msg.payload().attribute2();
                break;
            case 0xc0000003:
                m_attribute3 = msg.payload().attribute3();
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
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response1_2 = msg.payload().response1_2();
                m_response1_3 = msg.payload().response1_3();
                m_response1_4 = msg.payload().response1_4();
                m_response1_5 = msg.payload().response1_5();
                break;
            case 0x80000000:
                m_response0_0 = msg.payload().response0_0();
                m_response0_1 = msg.payload().response0_1();
                m_response0_2 = msg.payload().response0_2();
                break;
            case 0x80000002:
                m_response2 = msg.payload().response2();
                break;
            case 0x80000003:
                m_response1_2 = msg.payload().response1_2();
                break;
            case 0x80000004:
                m_response4_0 = msg.payload().response4_0();
                m_response1_1 = msg.payload().response1_1();
                m_response4_2 = msg.payload().response4_2();
                m_response4_3 = msg.payload().response4_3();
                m_response4_4 = msg.payload().response4_4();
                m_response4_5 = msg.payload().response4_5();
                break;
            case 0x80000005:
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
