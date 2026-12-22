/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

struct CProxyHandle {
    int m_0[3];
};

class CNavValue81ccc2c {
public:
    CNavValue81ccc2c &operator=(const CNavValue81ccc2c &other) __asm__("FUN_081ccc2c");

private:
    int m_0[12];
};

class CNavValue81da580 {
public:
    CNavValue81da580 &operator=(const CNavValue81da580 &other) __asm__("FUN_081da580");

private:
    int m_0[3];
};

class CNavValue8e32958 {
public:
    CNavValue8e32958 &operator=(const CNavValue8e32958 &other) __asm__("FUN_08e32958");

private:
    int m_0[16];
};

class CNavFunctionState {
public:
    virtual void read();

private:
    unsigned char m_4;
    unsigned char m_5;
    unsigned short m_6;
};

struct CSNCNavSpeechOutputValues {
    const int &value156() const { return m_156; }
    const int &value160() const { return m_160; }
    const int &value164() const { return m_164; }

    CNavValue81ccc2c m_0;
    unsigned char m_48;
    char m_pad49[3];
    CNavValue81da580 m_52;
    CNavFunctionState m_64;
    unsigned char m_72;
    char m_pad73[3];
    CProxyHandle m_76;
    CNavValue8e32958 m_88;
    unsigned char m_152;
    char m_pad153[1];
    unsigned short m_154;
    int m_156;
    int m_160;
    int m_164;
};

class CSNCNavSpeechOutputEvent : public CHBProxyMessage {
public:
    const CSNCNavSpeechOutputValues &values() const { return m_values; }

private:
    CSNCNavSpeechOutputValues m_values;
};

class CSNCNavSpeechOutputProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavSpeechOutputEvent &message) __asm__("FUN_081cea58");

private:
    CNavValue81ccc2c m_100;
    unsigned char m_148;
    char m_pad149[3];
    CNavValue81da580 m_152;
    char m_pad164[48];
    CNavFunctionState m_212;
    unsigned char m_220;
    char m_pad221[3];
    CProxyHandle m_224;
    CNavValue8e32958 m_236;
    unsigned char m_300;
    char m_pad301[1];
    unsigned short m_302;
    int m_304;
    int m_308;
    int m_312;
};

void CSNCNavSpeechOutputProxy::onMessage(const CSNCNavSpeechOutputEvent &message)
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
                m_148 = message.values().m_48;
                break;
            case 0xc0000002:
                m_152 = message.values().m_52;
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
                m_212 = message.values().m_64;
                m_220 = message.values().m_72;
                break;
            case 0x80000001:
                m_224 = message.values().m_76;
                m_212 = message.values().m_64;
                m_236 = message.values().m_88;
                break;
            case 0x80000002:
                m_300 = message.values().m_152;
                m_220 = message.values().m_72;
                break;
            case 0x80000003:
                m_224 = message.values().m_76;
                break;
            case 0x80000004:
                m_224 = message.values().m_76;
                break;
            case 0x80000006:
                m_224 = message.values().m_76;
                m_302 = message.values().m_154;
                break;
            case 0x80000005:
                m_224 = message.values().m_76;
                m_304 = message.values().value156();
                m_308 = message.values().value160();
                m_312 = message.values().value164();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
