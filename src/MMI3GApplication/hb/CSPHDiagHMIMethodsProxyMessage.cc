/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct DiagHMIMethodsReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern DiagHMIMethodsReplyMap replyMap __asm__("d_09d80a08");

struct DiagHMIMethodsData {
    const signed char &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const int &v16() const { return m_16; }
    const signed char &v20() const { return m_20; }

    signed char m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    signed char m_20;
};

class DiagHMIMethodsMessage {
public:
    const DiagHMIMethodsData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    DiagHMIMethodsData m_data;
};

class CSPHDiagHMIMethodsProxy {
public:
    void handleMessage(const DiagHMIMethodsMessage &message) __asm__("FUN_091780b8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[124];
    signed char m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    signed char m_144;
};

void CSPHDiagHMIMethodsProxy::handleMessage(const DiagHMIMethodsMessage &message)
{
    unsigned id = message.m_36;
    unsigned request = id;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000006:
                m_124 = message.data().v0();
                break;
            case 0x80000000:
                m_128 = message.data().v4();
                m_124 = message.data().v0();
                break;
            case 0x80000005:
                m_124 = message.data().v0();
                break;
            case 0x80000001:
                m_132 = message.data().v8();
                m_124 = message.data().v0();
                break;
            case 0x80000007:
                m_124 = message.data().v0();
                break;
            case 0x80000003:
                m_136 = message.data().v12();
                m_124 = message.data().v0();
                break;
            case 0x80000008:
                m_124 = message.data().v0();
                break;
            case 0x80000004:
                m_140 = message.data().v16();
                m_124 = message.data().v0();
                break;
            case 0x80000002:
                m_144 = message.data().v20();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = replyMap.m_ids[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_40);
}
