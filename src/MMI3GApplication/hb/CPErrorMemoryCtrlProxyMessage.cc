/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CErrorMemoryFilter {
public:
    CErrorMemoryFilter &operator=(const CErrorMemoryFilter &other) __asm__("FUN_08c7abb0");

private:
    int m_0[4];
};

struct CPErrorMemoryCtrlProxyAttributes {
    const int &v0() const { return m_0; }
    const CErrorMemoryFilter &v4() const { return m_4; }

    int m_0;
    CErrorMemoryFilter m_4;
};

class CPErrorMemoryCtrlProxyMessage {
public:
    const int &v56() const { return m_56.m_0; }
    const CErrorMemoryFilter &v60() const { return m_56.m_4; }
    const CPErrorMemoryCtrlProxyAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CPErrorMemoryCtrlProxyAttributes m_56;
};

class CPErrorMemoryCtrlProxy {
public:
    void handleMessage(const CPErrorMemoryCtrlProxyMessage &message) __asm__("FUN_0902c958");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[108];
    int m_108;
    CErrorMemoryFilter m_112;
};

struct CPErrorMemoryCtrlProxyEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const CPErrorMemoryCtrlProxyEventMap eventMap __asm__("d_09d7d744");

void CPErrorMemoryCtrlProxy::handleMessage(const CPErrorMemoryCtrlProxyMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    unsigned attribute = id;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000002:
                m_108 = message.attributes().v0();
                m_112 = message.attributes().v4();
                break;
            case 0x80000006:
                m_108 = message.attributes().v0();
                break;
            case 0x80000005:
                m_108 = message.attributes().v0();
                break;
            case 0x80000007:
                m_108 = message.attributes().v0();
                break;
            case 0x80000003:
                m_108 = message.attributes().v0();
                break;
            case 0x80000004:
                m_108 = message.attributes().v0();
                break;
            case 0x80000000:
                m_108 = message.attributes().v0();
                break;
            case 0x80000001:
                m_108 = message.attributes().v0();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = eventMap.m_ids[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_40);
}
