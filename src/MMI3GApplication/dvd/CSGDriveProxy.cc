/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

struct CDriveAttribute3 {
    CDriveAttribute3 &operator=(const CDriveAttribute3 &v) __asm__("FUN_08f6fce8");
    char m_0[44];
};

struct CDriveAttribute2 {
    CDriveAttribute2 &operator=(const CDriveAttribute2 &v) __asm__("FUN_08f6ff7c");
    char m_0[12];
};

struct CDriveAttribute4 {
    CDriveAttribute4 &operator=(const CDriveAttribute4 &v) __asm__("FUN_0844bb40");
    char m_0[16];
};

struct CDriveAttribute1 {
    CDriveAttribute1 &operator=(const CDriveAttribute1 &v) __asm__("FUN_08f6f92c");
    char m_0[12];
};

struct CDriveAttribute0 {
    CDriveAttribute0 &operator=(const CDriveAttribute0 &v) __asm__("FUN_08f700b8");
    char m_0[12];
};

struct CDriveAttribute5 {
    CDriveAttribute5 &operator=(const CDriveAttribute5 &v) __asm__("FUN_0844c22c");
    char m_0[16];
};

class CSGDrivePayload {
public:
    const CDriveAttribute3 &attribute3() const { return m_attribute3; }
    const CDriveAttribute2 &attribute2() const { return m_attribute2; }
    const CDriveAttribute4 &attribute4() const { return m_attribute4; }
    const CDriveAttribute1 &attribute1() const { return m_attribute1; }
    const CDriveAttribute0 &attribute0() const { return m_attribute0; }
    const CDriveAttribute5 &attribute5() const { return m_attribute5; }
    const int &attribute6() const { return m_attribute6; }
    const int &response0_0() const { return m_response0_0; }
    const int &response0_1() const { return m_response0_1; }
    const int &response1() const { return m_response1; }

private:
    CDriveAttribute3 m_attribute3;
    CDriveAttribute2 m_attribute2;
    CDriveAttribute4 m_attribute4;
    CDriveAttribute1 m_attribute1;
    CDriveAttribute0 m_attribute0;
    CDriveAttribute5 m_attribute5;
    int m_attribute6;
    int m_response0_0;
    int m_response0_1;
    int m_response1;
};

class CSGDriveProxyMessage : public CHBProxyMessage {
public:
    const CSGDrivePayload &payload() const { return m_payload; }

private:
    CSGDrivePayload m_payload;
};

class CSGDriveProxy : public CHBProxy {
public:
    void handleMessage(const CSGDriveProxyMessage &msg) __asm__("FUN_0844d164");

private:
    CDriveAttribute3 m_attribute3;
    CDriveAttribute2 m_attribute2;
    CDriveAttribute4 m_attribute4;
    CDriveAttribute1 m_attribute1;
    CDriveAttribute0 m_attribute0;
    CDriveAttribute5 m_attribute5;
    int m_attribute6;
    char m_pad216[40];
    int m_response0_0;
    int m_response0_1;
    int m_response1;
};

void CSGDriveProxy::handleMessage(const CSGDriveProxyMessage &msg)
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
            case 0xc0000003:
                m_attribute3 = msg.payload().attribute3();
                break;
            case 0xc0000002:
                m_attribute2 = msg.payload().attribute2();
                break;
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc0000001:
                m_attribute1 = msg.payload().attribute1();
                break;
            case 0xc0000000:
                m_attribute0 = msg.payload().attribute0();
                break;
            case 0xc0000005:
                m_attribute5 = msg.payload().attribute5();
                break;
            case 0xc0000006:
                m_attribute6 = msg.payload().attribute6();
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
                m_response1 = msg.payload().response1();
                break;
            case 0x80000002:
                m_response1 = msg.payload().response1();
                break;
            case 0x80000003:
                m_response1 = msg.payload().response1();
                break;
            case 0x80000004:
                m_response1 = msg.payload().response1();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, msg.m_sequence);
}
