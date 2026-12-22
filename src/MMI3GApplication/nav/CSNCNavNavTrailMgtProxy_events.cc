/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

struct CProxyHandle {
    int m_0[3];
};

class CNavLocation {
public:
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_081b03bc");

private:
    int m_0[5];
};

struct CSNCNavNavTrailMgtValues {
    const int &value12() const { return m_12; }
    const int &value36() const { return m_36; }
    const int &value40() const { return m_40; }
    const int &value44() const { return m_44; }

    CProxyHandle m_0;
    int m_12;
    CNavLocation m_16;
    int m_36;
    int m_40;
    int m_44;
};

class CSNCNavNavTrailMgtEvent : public CHBProxyMessage {
public:
    const CSNCNavNavTrailMgtValues &values() const { return m_values; }

private:
    CSNCNavNavTrailMgtValues m_values;
};

class CSNCNavNavTrailMgtProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavNavTrailMgtEvent &message) __asm__("FUN_081dd550");

private:
    char m_pad100[24];
    CProxyHandle m_124;
    int m_136;
    CNavLocation m_140;
    int m_160;
    int m_164;
    int m_168;
};

void CSNCNavNavTrailMgtProxy::onMessage(const CSNCNavNavTrailMgtEvent &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_124 = message.values().m_0;
                m_136 = message.values().value12();
                break;
            case 0x80000001:
                m_124 = message.values().m_0;
                m_140 = message.values().m_16;
                break;
            case 0x80000002:
                m_124 = message.values().m_0;
                m_140 = message.values().m_16;
                break;
            case 0x80000003:
                m_124 = message.values().m_0;
                m_140 = message.values().m_16;
                break;
            case 0x80000004:
                m_124 = message.values().m_0;
                m_140 = message.values().m_16;
                break;
            case 0x80000005:
                m_124 = message.values().m_0;
                m_160 = message.values().value36();
                m_164 = message.values().value40();
                m_168 = message.values().value44();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
