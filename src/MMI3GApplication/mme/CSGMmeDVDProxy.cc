/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc5b4");

struct CMmeDVDAttribute13 {
    CMmeDVDAttribute13 &operator=(const CMmeDVDAttribute13 &v) __asm__("FUN_084572c4");
    char m_0[24];
};

struct CMmeDVDAttribute2 {
    char m_0[24];
};

struct CMmeDVDAttribute4 {
    CMmeDVDAttribute4 &operator=(const CMmeDVDAttribute4 &v) __asm__("FUN_08457a74");
    char m_0[36];
};

struct CMmeDVDAttribute0 {
    int m_0[3];
};

struct CMmeDVDAttribute5 {
    CMmeDVDAttribute5 &operator=(const CMmeDVDAttribute5 &v) __asm__("FUN_08457b7c");
    char m_0[24];
};

struct CMmeDVDAttribute8 {
    char m_0[6];
};

class CSGMmeDVDPayload {
public:
    const int &attribute3() const { return m_attribute3; }
    const CMmeDVDAttribute13 &attribute13() const { return m_attribute13; }
    const CMmeDVDAttribute2 &attribute2() const { return m_attribute2; }
    const CMmeDVDAttribute4 &attribute4() const { return m_attribute4; }
    const CMmeDVDAttribute0 &attribute0() const { return m_attribute0; }
    const CMmeDVDAttribute5 &attribute5() const { return m_attribute5; }
    const unsigned short &attribute9() const { return m_attribute9; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute6() const { return m_attribute6; }
    const unsigned short &attribute11() const { return m_attribute11; }
    const CMmeDVDAttribute8 &attribute8() const { return m_attribute8; }
    const int &attribute7() const { return m_attribute7; }
    const int &attribute10() const { return m_attribute10; }
    const int &attribute12() const { return m_attribute12; }
    const int &response0_0() const { return m_response0_0; }
    const int &response0_1() const { return m_response0_1; }
    const long long &response0_2() const { return m_response0_2; }
    const int &response1_0() const { return m_response1_0; }
    const long long &response1_1() const { return m_response1_1; }
    const int &response2() const { return m_response2; }

private:
    int m_attribute3;
    CMmeDVDAttribute13 m_attribute13;
    CMmeDVDAttribute2 m_attribute2;
    CMmeDVDAttribute4 m_attribute4;
    CMmeDVDAttribute0 m_attribute0;
    CMmeDVDAttribute5 m_attribute5;
    unsigned short m_attribute9;
    char m_pad126[2];
    int m_attribute1;
    int m_attribute6;
    unsigned short m_attribute11;
    char m_pad138[2];
    CMmeDVDAttribute8 m_attribute8;
    char m_pad146[2];
    int m_attribute7;
    int m_attribute10;
    int m_attribute12;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
    int m_response2;
};

class CSGMmeDVDProxyMessage : public CHBProxyMessage {
public:
    const CSGMmeDVDPayload &payload() const { return m_payload; }

private:
    CSGMmeDVDPayload m_payload;
};

class CSGMmeDVDProxy : public CHBProxy {
public:
    void handleMessage(const CSGMmeDVDProxyMessage &msg) __asm__("FUN_08459440");

private:
    int m_attribute3;
    CMmeDVDAttribute13 m_attribute13;
    CMmeDVDAttribute2 m_attribute2;
    CMmeDVDAttribute4 m_attribute4;
    CMmeDVDAttribute0 m_attribute0;
    CMmeDVDAttribute5 m_attribute5;
    unsigned short m_attribute9;
    char m_pad226[2];
    int m_attribute1;
    int m_attribute6;
    unsigned short m_attribute11;
    char m_pad238[2];
    CMmeDVDAttribute8 m_attribute8;
    char m_pad246[2];
    int m_attribute7;
    int m_attribute10;
    int m_attribute12;
    char m_pad260[80];
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
    int m_response2;
};

void CSGMmeDVDProxy::handleMessage(const CSGMmeDVDProxyMessage &msg)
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
            case 0xc0000003:
                m_attribute3 = msg.payload().attribute3();
                break;
            case 0xc000000d:
                m_attribute13 = msg.payload().attribute13();
                break;
            case 0xc0000002:
                m_attribute2 = msg.payload().attribute2();
                break;
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc0000000:
                m_attribute0 = msg.payload().attribute0();
                break;
            case 0xc0000005:
                m_attribute5 = msg.payload().attribute5();
                break;
            case 0xc0000009:
                m_attribute9 = msg.payload().attribute9();
                break;
            case 0xc0000001:
                m_attribute1 = msg.payload().attribute1();
                break;
            case 0xc0000006:
                m_attribute6 = msg.payload().attribute6();
                break;
            case 0xc000000b:
                m_attribute11 = msg.payload().attribute11();
                break;
            case 0xc0000008:
                m_attribute8 = msg.payload().attribute8();
                break;
            case 0xc0000007:
                m_attribute7 = msg.payload().attribute7();
                break;
            case 0xc000000a:
                m_attribute10 = msg.payload().attribute10();
                break;
            case 0xc000000c:
                m_attribute12 = msg.payload().attribute12();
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
            case 0x80000002:
                m_response2 = msg.payload().response2();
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
