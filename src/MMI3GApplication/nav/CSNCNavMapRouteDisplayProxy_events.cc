/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

struct CProxyHandle {
    int m_0[3];
};

class CNavValue8df096c {
public:
    CNavValue8df096c &operator=(const CNavValue8df096c &other) __asm__("FUN_08df096c");

private:
    int m_0[9];
};

struct CSNCNavMapRouteDisplayValues {
    const int &value84() const { return m_84; }
    const int &value88() const { return m_88; }
    const int &value92() const { return m_92; }

    CNavValue8df096c m_0;
    CProxyHandle m_36;
    CNavValue8df096c m_48;
    int m_84;
    int m_88;
    int m_92;
};

class CSNCNavMapRouteDisplayEvent : public CHBProxyMessage {
public:
    const CSNCNavMapRouteDisplayValues &values() const { return m_values; }

private:
    CSNCNavMapRouteDisplayValues m_values;
};

class CSNCNavMapRouteDisplayProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavMapRouteDisplayEvent &message) __asm__("FUN_081da998");

private:
    CNavValue8df096c m_100;
    char m_pad136[24];
    CProxyHandle m_160;
    CNavValue8df096c m_172;
    int m_208;
    int m_212;
    int m_216;
};

void CSNCNavMapRouteDisplayProxy::onMessage(const CSNCNavMapRouteDisplayEvent &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = message.values().m_0;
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
                m_160 = message.values().m_36;
                m_172 = message.values().m_48;
                break;
            case 0x80000001:
                m_160 = message.values().m_36;
                m_208 = message.values().value84();
                m_212 = message.values().value88();
                m_216 = message.values().value92();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
