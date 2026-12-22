/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc604");

struct CMmeRipAttribute0 {
    char m_0[52];
};

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

struct CMmeRipResponse0Value1 {
    char m_0[24];
};

struct CMmeRipResponse1Value2 {
    char m_0[32];
};

struct CMmeRipJob {
    long long m_0;
    long long m_8;
    CHBString m_16;
    int m_20;
};

struct CMmeRipNames {
    CHBString m_0;
    CHBString m_4;
};

class CSGMmeRipPayload {
public:
    const CMmeRipAttribute0 &attribute0() const { return m_attribute0; }
    const CMmeRipJob &job() const { return m_job; }
    const long long &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }
    const int &attribute4() const { return m_attribute4; }
    const CMmeRipNames &names() const { return m_names; }
    const int &response0_0() const { return m_response0_0; }
    const CMmeRipResponse0Value1 &response0_1() const { return m_response0_1; }
    const int &response1_0() const { return m_response1_0; }
    const int &response1_1() const { return m_response1_1; }
    const CMmeRipResponse1Value2 &response1_2() const { return m_response1_2; }
    const int &response2_0() const { return m_response2_0; }

private:
    CMmeRipAttribute0 m_attribute0;
    CMmeRipJob m_job;
    long long m_attribute2;
    int m_attribute3;
    int m_attribute4;
    CMmeRipNames m_names;
    int m_response0_0;
    CMmeRipResponse0Value1 m_response0_1;
    int m_response1_0;
    int m_response1_1;
    CMmeRipResponse1Value2 m_response1_2;
    int m_response2_0;
};

class CSGMmeRipProxyMessage : public CHBProxyMessage {
public:
    const CSGMmeRipPayload &payload() const { return m_payload; }

private:
    CSGMmeRipPayload m_payload;
};

class CSGMmeRipProxy : public CHBProxy {
public:
    void handleMessage(const CSGMmeRipProxyMessage &msg) __asm__("FUN_0845c5b8");

private:
    CMmeRipAttribute0 m_attribute0;
    CMmeRipJob m_job;
    long long m_attribute2;
    int m_attribute3;
    int m_attribute4;
    CMmeRipNames m_names;
    char m_pad200[48];
    int m_response0_0;
    CMmeRipResponse0Value1 m_response0_1;
    int m_response1_0;
    int m_response1_1;
    CMmeRipResponse1Value2 m_response1_2;
    int m_response2_0;
};

void CSGMmeRipProxy::handleMessage(const CSGMmeRipProxyMessage &msg)
{
    unsigned id = msg.m_id;
    unsigned responseId = id;
    unsigned type = msg.m_type;
    bool valid = false;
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
                m_job = msg.payload().job();
                break;
            case 0xc0000002:
                m_attribute2 = msg.payload().attribute2();
                break;
            case 0xc0000003:
                m_attribute3 = msg.payload().attribute3();
                break;
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc0000005:
                m_names = msg.payload().names();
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
            case 0x80000001:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                m_response1_2 = msg.payload().response1_2();
                break;
            case 0x80000002:
                m_response2_0 = msg.payload().response2_0();
                m_response1_1 = msg.payload().response1_1();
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
