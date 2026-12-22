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

class ClientValueA {
public:
    ClientValueA &operator=(const ClientValueA &other) __asm__("FUN_08444368");

private:
    int m_0[4];
};

class ClientValueB {
public:
    ClientValueB &operator=(const ClientValueB &other) __asm__("FUN_0876d064");

private:
    int m_0[4];
};

class ClientMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const ClientValueB &v56() const { return m_56; }
    const ClientValueB &v72() const { return m_72; }
    const int &v88() const { return m_88; }
    const ClientValueA &v92() const { return m_92; }
    const ClientValueA &v108() const { return m_108; }
    const int &v124() const { return m_124; }
    const int &v128() const { return m_128; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    ClientValueB m_56;
    ClientValueB m_72;
    int m_88;
    ClientValueA m_92;
    ClientValueA m_108;
    int m_124;
    int m_128;
};

class CPClientProxy {
public:
    void handleMessage(const ClientMessage &message) __asm__("FUN_08768c60");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    ClientValueB m_100;
    ClientValueB m_116;
    int m_132;
    ClientValueA m_136;
    ClientValueA m_152;
    int m_168;
    int m_172;
};

void CPClientProxy::handleMessage(const ClientMessage &message)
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
            case 0xc0000001:
                m_100 = message.v56();
                break;
            case 0xc0000000:
                m_116 = message.v72();
                break;
            case 0xc0000002:
                m_132 = message.v88();
                break;
            case 0xc0000003:
                m_136 = message.v92();
                break;
            case 0xc0000004:
                m_152 = message.v108();
                break;
            case 0xc0000005:
                m_168 = message.v124();
                break;
            case 0xc0000006:
                m_172 = message.v128();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
