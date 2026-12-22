/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

class CSGMmeBrowsePayload {
public:
    const long long &attribute0() const { return m_attribute0; }
    const long long &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const int &response0_0() const { return m_response0_0; }
    const int &response0_1() const { return m_response0_1; }
    const long long &response0_2() const { return m_response0_2; }
    const int &response1_0() const { return m_response1_0; }
    const long long &response1_1() const { return m_response1_1; }

private:
    long long m_attribute0;
    long long m_attribute1;
    int m_attribute2;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
};

class CSGMmeBrowseProxyMessage : public CHBProxyMessage {
public:
    const CSGMmeBrowsePayload &payload() const { return m_payload; }

private:
    CSGMmeBrowsePayload m_payload;
};

class CSGMmeBrowseProxy : public CHBProxy {
public:
    void handleMessage(const CSGMmeBrowseProxyMessage &msg) __asm__("FUN_0845ee28");

private:
    long long m_attribute0;
    long long m_attribute1;
    int m_attribute2;
    char m_pad120[32];
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
};

void CSGMmeBrowseProxy::handleMessage(const CSGMmeBrowseProxyMessage &msg)
{
    unsigned type = msg.m_type;
    unsigned id = msg.m_id;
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
            case 0xc0000002:
                m_attribute2 = msg.payload().attribute2();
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
                m_response0_2 = msg.payload().response0_2();
                break;
            case 0x80000001:
                m_response1_0 = msg.payload().response1_0();
                m_response1_1 = msg.payload().response1_1();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, msg.m_sequence);
}
