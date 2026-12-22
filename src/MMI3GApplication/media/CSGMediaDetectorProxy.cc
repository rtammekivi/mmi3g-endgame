/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

struct CMediaDetectorAttribute1 {
    CMediaDetectorAttribute1 &operator=(const CMediaDetectorAttribute1 &v) __asm__("FUN_084681bc");
    char m_0[32];
};

struct CMediaDetectorAttribute0 {
    CMediaDetectorAttribute0 &operator=(const CMediaDetectorAttribute0 &v) __asm__("FUN_08468290");
    char m_0[24];
};

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

class CSGMediaDetectorPayload {
public:
    const CMediaDetectorAttribute1 &attribute1() const { return m_attribute1; }
    const CMediaDetectorAttribute0 &attribute0() const { return m_attribute0; }
    const CHBString &response0_0() const { return m_response0_0; }
    const CHBString &response0_1() const { return m_response0_1; }
    const CHBString &response0_2() const { return m_response0_2; }

private:
    CMediaDetectorAttribute1 m_attribute1;
    CMediaDetectorAttribute0 m_attribute0;
    CHBString m_response0_0;
    CHBString m_response0_1;
    CHBString m_response0_2;
};

class CSGMediaDetectorProxyMessage : public CHBProxyMessage {
public:
    const CSGMediaDetectorPayload &payload() const { return m_payload; }

private:
    CSGMediaDetectorPayload m_payload;
};

class CSGMediaDetectorProxy : public CHBProxy {
public:
    void handleMessage(const CSGMediaDetectorProxyMessage &msg) __asm__("FUN_08468ae4");

private:
    CMediaDetectorAttribute1 m_attribute1;
    CMediaDetectorAttribute0 m_attribute0;
    char m_pad156[20];
    CHBString m_response0_0;
    CHBString m_response0_1;
    CHBString m_response0_2;
};

void CSGMediaDetectorProxy::handleMessage(const CSGMediaDetectorProxyMessage &msg)
{
    unsigned id = msg.m_id;
    unsigned type = msg.m_type;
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
            }
        }
        break;
    }
    dispatch(id, id, type, msg.m_sequence);
}
