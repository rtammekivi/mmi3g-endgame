/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBString.h"

void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

struct BrokenDownTime {
    BrokenDownTime &operator=(const BrokenDownTime &other)
    {
        copyMemory(this, &other, 44);
        return *this;
    }

    int m_0[11];
};

struct TimeServiceData {
    const int &v0() const { return m_0; }
    const short &v4() const { return m_4; }
    const CHBString &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const int &v16() const { return m_16; }
    const int &v20() const { return m_20; }
    const int &v24() const { return m_24; }
    const short &v28() const { return m_28; }
    const BrokenDownTime &v32() const { return m_32; }
    const int &v76() const { return m_76; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }

    int m_0;
    short m_4;
    CHBString m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    short m_28;
    BrokenDownTime m_32;
    int m_76;
    int m_80;
    int m_84;
};

struct TimeServiceRequestData {
    int m_0;
    int m_mode;
    char m_8[24];
    BrokenDownTime m_time;
};

class TimeServiceRequest {
public:
    TimeServiceRequestData &data() { return m_data; }

private:
    char m_0[56];
    TimeServiceRequestData m_data;
};

class TimeServiceMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const TimeServiceData &data() const { return m_data; }

    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_44[12];
    TimeServiceData m_data;
};

class CTimeServiceProxy {
public:
    void setSystemTime(const BrokenDownTime &time, const int &mode) __asm__("FUN_09050498");
    void handleMessage(const TimeServiceMessage &message) __asm__("FUN_090506b8");

private:
    TimeServiceRequest *createRequest(int request) __asm__("FUN_09050444");
    void send(TimeServiceRequest *request) __asm__("FUN_08093164");
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_version;
    char m_42[58];
    int m_100;
    short m_104;
    CHBString m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    short m_128;
    BrokenDownTime m_132;
    int m_176;
    int m_180;
    int m_184;
};

void CTimeServiceProxy::setSystemTime(const BrokenDownTime &time, const int &mode)
{
    TimeServiceRequest *request = createRequest(7);
    TimeServiceRequestData &data = request->data();
    data.m_time = time;
    data.m_mode = mode;
    send(request);
}

void CTimeServiceProxy::handleMessage(const TimeServiceMessage &message)
{
    unsigned id = message.m_id;
    unsigned request = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = message.data().v0();
                break;
            case 0xc0000001:
                m_104 = message.data().v4();
                break;
            case 0xc0000002:
                m_108 = message.data().v8();
                break;
            case 0xc0000004:
                m_112 = message.data().v12();
                break;
            case 0xc0000003:
                m_116 = message.data().v16();
                break;
            case 0xc0000005:
                m_120 = message.data().v20();
                break;
            case 0xc0000006:
                m_124 = message.data().v24();
                break;
            case 0xc0000007:
                m_128 = message.data().v28();
                break;
            case 0xc0000008:
                m_132 = message.data().v32();
                break;
            case 0xc0000009:
                m_176 = message.data().v76();
                break;
            case 0xc000000a:
                m_180 = message.data().v80();
                break;
            case 0xc000000b:
                m_184 = message.data().v84();
                break;
            }
        }
        break;
    }
    dispatch(request, id, type, message.m_sequence);
}
