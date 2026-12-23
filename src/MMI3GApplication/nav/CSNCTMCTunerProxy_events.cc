/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

class CTMCFilterSettings {
public:
    CTMCFilterSettings &operator=(const CTMCFilterSettings &other) __asm__("FUN_081b29ec");

private:
    int m_0[10];
};

class CTMCSourceSettings {
public:
    CTMCSourceSettings &operator=(const CTMCSourceSettings &other) __asm__("FUN_081b2aec");

private:
    int m_0[15];
};

class CHBByteBuffer {
public:
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

struct CSNCTMCTunerValues {
    int m_0;
    CTMCFilterSettings m_4;
    CTMCSourceSettings m_44;
    CHBByteBuffer m_104;
    int m_128;
    unsigned short m_132;
};

class CSNCTMCTunerEvent : public CHBProxyMessage {
public:
    const CSNCTMCTunerValues &values() const { return m_values; }

private:
    CSNCTMCTunerValues m_values;
};

class CSNCTMCTunerProxy : public CHBProxy {
public:
    void onMessage(const CSNCTMCTunerEvent &message) __asm__("FUN_08e4a9a0");

private:
    int m_100;
    CTMCFilterSettings m_104;
    CTMCSourceSettings m_144;
    CHBByteBuffer m_204;
    int m_228;
    unsigned short m_232;
};

void CSNCTMCTunerProxy::onMessage(const CSNCTMCTunerEvent &message)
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
            case 0xc0000001:
                m_104 = message.values().m_4;
                break;
            case 0xc0000002:
                m_144 = message.values().m_44;
                break;
            case 0xc0000003:
                m_204 = message.values().m_104;
                break;
            case 0xc0000004:
                m_228 = message.values().m_128;
                break;
            case 0xc0000005:
                m_232 = message.values().m_132;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
