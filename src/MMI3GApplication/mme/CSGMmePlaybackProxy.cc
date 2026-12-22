/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc6a4");

struct CMmePlaybackAttribute3 {
    CMmePlaybackAttribute3 &operator=(const CMmePlaybackAttribute3 &v) __asm__("FUN_0845fb82");
    char m_0[8];
};

struct CMmePlaybackAttribute0 {
    CMmePlaybackAttribute0 &operator=(const CMmePlaybackAttribute0 &v) __asm__("FUN_0845fc0c");
    char m_0[32];
};

struct CMmePlaybackAttribute6 {
    CMmePlaybackAttribute6 &operator=(const CMmePlaybackAttribute6 &v) __asm__("FUN_0845fcd0");
    char m_0[24];
};

struct CVideoInfo {
    CVideoInfo &operator=(const CVideoInfo &v) __asm__("FUN_08f75f20");
    char m_0[20];
};

struct CMmePlaybackAttribute13 {
    CMmePlaybackAttribute13 &operator=(const CMmePlaybackAttribute13 &v) __asm__("FUN_08f75db8");
    char m_0[24];
};

struct CMmePlaybackAttribute11 {
    CMmePlaybackAttribute11 &operator=(const CMmePlaybackAttribute11 &v) __asm__("FUN_0845fd72");
    char m_0[16];
};

struct CMmePlaybackAttribute12 {
    char m_0[20];
};

struct CMmePlaybackResponse6 {
    CMmePlaybackResponse6 &operator=(const CMmePlaybackResponse6 &v) __asm__("FUN_084607c8");
    char m_0[20];
};

struct CMmePlaybackResponse5Value0 {
    CMmePlaybackResponse5Value0 &operator=(const CMmePlaybackResponse5Value0 &v) __asm__("FUN_08461880");
    char m_0[48];
};

class CSGMmePlaybackPayload {
public:
    const int &attribute7() const { return m_attribute7; }
    const CMmePlaybackAttribute3 &attribute3() const { return m_attribute3; }
    const int &attribute9() const { return m_attribute9; }
    const CMmePlaybackAttribute0 &attribute0() const { return m_attribute0; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const int &attribute4() const { return m_attribute4; }
    const CMmePlaybackAttribute6 &attribute6() const { return m_attribute6; }
    const long long &attribute5() const { return m_attribute5; }
    const long long &attribute8() const { return m_attribute8; }
    const CVideoInfo &attribute10() const { return m_attribute10; }
    const CMmePlaybackAttribute13 &attribute13() const { return m_attribute13; }
    const CMmePlaybackAttribute11 &attribute11() const { return m_attribute11; }
    const CMmePlaybackAttribute12 &attribute12() const { return m_attribute12; }
    const int &response0_0() const { return m_response0_0; }
    const int &response0_1() const { return m_response0_1; }
    const long long &response0_2() const { return m_response0_2; }
    const int &response1_0() const { return m_response1_0; }
    const long long &response1_1() const { return m_response1_1; }
    const long long &response1_2() const { return m_response1_2; }
    const long long &response2() const { return m_response2; }
    const long long &response3() const { return m_response3; }
    const int &response4_0() const { return m_response4_0; }
    const long long &response4_1() const { return m_response4_1; }
    const CMmePlaybackResponse6 &response6() const { return m_response6; }
    const CMmePlaybackResponse5Value0 &response5_0() const { return m_response5_0; }
    const int &response5_1() const { return m_response5_1; }

private:
    int m_attribute7;
    CMmePlaybackAttribute3 m_attribute3;
    int m_attribute9;
    CMmePlaybackAttribute0 m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute4;
    CMmePlaybackAttribute6 m_attribute6;
    long long m_attribute5;
    long long m_attribute8;
    CVideoInfo m_attribute10;
    CMmePlaybackAttribute13 m_attribute13;
    CMmePlaybackAttribute11 m_attribute11;
    CMmePlaybackAttribute12 m_attribute12;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
    long long m_response1_2;
    long long m_response2;
    long long m_response3;
    int m_response4_0;
    long long m_response4_1;
    CMmePlaybackResponse6 m_response6;
    CMmePlaybackResponse5Value0 m_response5_0;
    int m_response5_1;
};

class CSGMmePlaybackProxyMessage : public CHBProxyMessage {
public:
    const CSGMmePlaybackPayload &payload() const { return m_payload; }

private:
    CSGMmePlaybackPayload m_payload;
};

class CSGMmePlaybackProxy : public CHBProxy {
public:
    void handleMessage(const CSGMmePlaybackProxyMessage &msg) __asm__("FUN_08462b9c");

private:
    int m_attribute7;
    CMmePlaybackAttribute3 m_attribute3;
    int m_attribute9;
    CMmePlaybackAttribute0 m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute4;
    CMmePlaybackAttribute6 m_attribute6;
    long long m_attribute5;
    long long m_attribute8;
    CVideoInfo m_attribute10;
    CMmePlaybackAttribute13 m_attribute13;
    CMmePlaybackAttribute11 m_attribute11;
    CMmePlaybackAttribute12 m_attribute12;
    char m_pad280[108];
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
    long long m_response1_2;
    long long m_response2;
    long long m_response3;
    int m_response4_0;
    long long m_response4_1;
    CMmePlaybackResponse6 m_response6;
    CMmePlaybackResponse5Value0 m_response5_0;
    int m_response5_1;
};

void CSGMmePlaybackProxy::handleMessage(const CSGMmePlaybackProxyMessage &msg)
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
            case 0xc0000007:
                m_attribute7 = msg.payload().attribute7();
                break;
            case 0xc0000003:
                m_attribute3 = msg.payload().attribute3();
                break;
            case 0xc0000009:
                m_attribute9 = msg.payload().attribute9();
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
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc0000006:
                m_attribute6 = msg.payload().attribute6();
                break;
            case 0xc0000005:
                m_attribute5 = msg.payload().attribute5();
                break;
            case 0xc0000008:
                m_attribute8 = msg.payload().attribute8();
                break;
            case 0xc000000a:
                m_attribute10 = msg.payload().attribute10();
                break;
            case 0xc000000d:
                m_attribute13 = msg.payload().attribute13();
                break;
            case 0xc000000b:
                m_attribute11 = msg.payload().attribute11();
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
                m_response1_2 = msg.payload().response1_2();
                break;
            case 0x80000002:
                m_response2 = msg.payload().response2();
                break;
            case 0x80000003:
                m_response3 = msg.payload().response3();
                break;
            case 0x80000004:
                m_response4_0 = msg.payload().response4_0();
                m_response4_1 = msg.payload().response4_1();
                break;
            case 0x80000006:
                m_response6 = msg.payload().response6();
                break;
            case 0x80000005:
                m_response5_0 = msg.payload().response5_0();
                m_response5_1 = msg.payload().response5_1();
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
