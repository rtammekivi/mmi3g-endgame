/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class MedialistValueA {
public:
    MedialistValueA &operator=(const MedialistValueA &other) __asm__("FUN_0918cd5c");

private:
    int m_0[17];
};

class MedialistValueB {
public:
    MedialistValueB &operator=(const MedialistValueB &other) __asm__("FUN_0918ce30");

private:
    int m_0[10];
};

class MedialistValueC {
public:
    MedialistValueC &operator=(const MedialistValueC &other) __asm__("FUN_0918cf04");

private:
    int m_0;
};

struct MedialistData {
    const MedialistValueA &v0() const { return m_0; }
    const MedialistValueB &v68() const { return m_68; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }
    const MedialistValueC &v116() const { return m_116; }

    MedialistValueA m_0;
    MedialistValueB m_68;
    int m_108;
    int m_112;
    MedialistValueC m_116;
};

class MedialistMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const MedialistData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    MedialistData m_data;
};

class CSPHMedialistProxy {
public:
    void handleMessage(const MedialistMessage &message) __asm__("FUN_0918da90");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    MedialistValueA m_100;
    MedialistValueB m_168;
    int m_208;
    int m_212;
    MedialistValueC m_216;
};

void CSPHMedialistProxy::handleMessage(const MedialistMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_36 = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = message.data().v0();
                break;
            case 0xc0000002:
                m_168 = message.data().v68();
                break;
            case 0xc0000001:
                m_208 = message.data().v108();
                break;
            case 0xc0000003:
                m_212 = message.data().v112();
                break;
            case 0xc0000004:
                m_216 = message.data().v116();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
