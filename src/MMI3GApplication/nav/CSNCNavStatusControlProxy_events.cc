/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

struct CProxyHandle {
    int m_0[3];
};

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CNavValue81cbe30 {
public:
    CNavValue81cbe30 &operator=(const CNavValue81cbe30 &other) __asm__("FUN_081cbe30");

private:
    int m_0[7];
};

class CNavValue81cbea4 {
public:
    CNavValue81cbea4 &operator=(const CNavValue81cbea4 &other) __asm__("FUN_081cbea4");

private:
    int m_0;
};

class CNavValue81cbf18 {
public:
    CNavValue81cbf18 &operator=(const CNavValue81cbf18 &other) __asm__("FUN_081cbf18");

private:
    int m_0[3];
};

class CNavValue81cc100 {
public:
    CNavValue81cc100 &operator=(const CNavValue81cc100 &other) __asm__("FUN_081cc100");

private:
    int m_0[5];
};

class CNavValue81ccc2c {
public:
    CNavValue81ccc2c &operator=(const CNavValue81ccc2c &other) __asm__("FUN_081ccc2c");

private:
    int m_0[12];
};

class CNavValue81ccc64 {
public:
    CNavValue81ccc64 &operator=(const CNavValue81ccc64 &other) __asm__("FUN_081ccc64");

private:
    int m_0[6];
};

class CNavValue81ccc8c {
public:
    CNavValue81ccc8c &operator=(const CNavValue81ccc8c &other) __asm__("FUN_081ccc8c");

private:
    int m_0[6];
};

class CNavValue8df096c {
public:
    CNavValue8df096c &operator=(const CNavValue8df096c &other) __asm__("FUN_08df096c");

private:
    int m_0[9];
};

class CNavFunctionState {
public:
    virtual void read();

private:
    unsigned char m_4;
    unsigned char m_5;
    unsigned short m_6;
};

struct CSNCNavStatusControlValues {
    const int &value284() const { return m_284; }
    const int &value288() const { return m_288; }
    const int &value292() const { return m_292; }

    unsigned char m_0;
    char m_pad1[3];
    CNavValue81cbe30 m_4;
    CNavValue81ccc2c m_32;
    CNavValue81ccc2c m_80;
    CNavValue81ccc64 m_128;
    CNavValue81ccc8c m_152;
    CNavValue81cbea4 m_176;
    unsigned char m_180;
    unsigned char m_181;
    char m_pad182[2];
    CNavValue81cc100 m_184;
    CNavValue81cbf18 m_204;
    CProxyHandle m_216;
    unsigned char m_228;
    char m_pad229[3];
    CNavFunctionState m_232;
    unsigned char m_240;
    unsigned char m_241;
    unsigned char m_242;
    unsigned char m_243;
    CNavValue8df096c m_244;
    CHBString m_280;
    int m_284;
    int m_288;
    int m_292;
    CNavValue8df096c m_296;
    unsigned short m_332;
};

class CSNCNavStatusControlEvent : public CHBProxyMessage {
public:
    const CSNCNavStatusControlValues &values() const { return m_values; }

private:
    CSNCNavStatusControlValues m_values;
};

class CSNCNavStatusControlProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavStatusControlEvent &message) __asm__("FUN_081cccb4");

private:
    unsigned char m_100;
    char m_pad101[3];
    CNavValue81cbe30 m_104;
    CNavValue81ccc2c m_132;
    CNavValue81ccc2c m_180;
    CNavValue81ccc64 m_228;
    CNavValue81ccc8c m_252;
    CNavValue81cbea4 m_276;
    unsigned char m_280;
    unsigned char m_281;
    char m_pad282[2];
    CNavValue81cc100 m_284;
    CNavValue81cbf18 m_304;
    char m_pad316[100];
    CProxyHandle m_416;
    unsigned char m_428;
    char m_pad429[3];
    CNavFunctionState m_432;
    unsigned char m_440;
    unsigned char m_441;
    unsigned char m_442;
    unsigned char m_443;
    CNavValue8df096c m_444;
    CHBString m_480;
    int m_484;
    int m_488;
    int m_492;
    CNavValue8df096c m_496;
    unsigned short m_532;
};

void CSNCNavStatusControlProxy::onMessage(const CSNCNavStatusControlEvent &message)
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
                m_132 = message.values().m_32;
                break;
            case 0xc0000003:
                m_180 = message.values().m_80;
                break;
            case 0xc0000004:
                m_228 = message.values().m_128;
                break;
            case 0xc0000005:
                m_252 = message.values().m_152;
                break;
            case 0xc0000006:
                m_276 = message.values().m_176;
                break;
            case 0xc0000007:
                m_280 = message.values().m_180;
                break;
            case 0xc0000008:
                m_281 = message.values().m_181;
                break;
            case 0xc0000009:
                m_284 = message.values().m_184;
                break;
            case 0xc000000a:
                m_304 = message.values().m_204;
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
                m_416 = message.values().m_216;
                m_428 = message.values().m_228;
                break;
            case 0x80000001:
                m_432 = message.values().m_232;
                m_440 = message.values().m_240;
                break;
            case 0x80000002:
                m_432 = message.values().m_232;
                m_440 = message.values().m_240;
                break;
            case 0x80000003:
                m_441 = message.values().m_241;
                break;
            case 0x80000004:
                m_442 = message.values().m_242;
                break;
            case 0x80000005:
                m_416 = message.values().m_216;
                m_443 = message.values().m_243;
                m_444 = message.values().m_244;
                break;
            case 0x80000006:
                m_416 = message.values().m_216;
                m_480 = message.values().m_280;
                break;
            case 0x80000007:
                m_416 = message.values().m_216;
                m_484 = message.values().value284();
                m_488 = message.values().value288();
                m_492 = message.values().value292();
                break;
            case 0x80000008:
                m_416 = message.values().m_216;
                m_496 = message.values().m_296;
                break;
            case 0x80000009:
                m_416 = message.values().m_216;
                m_532 = message.values().m_332;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
