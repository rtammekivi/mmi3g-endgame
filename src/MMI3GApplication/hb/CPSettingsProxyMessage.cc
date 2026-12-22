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

class SettingsValueA {
public:
    SettingsValueA &operator=(const SettingsValueA &other) __asm__("FUN_0870790a");

private:
    int m_0[3];
};

class SettingsValueB {
public:
    SettingsValueB &operator=(const SettingsValueB &other) __asm__("FUN_08707966");

private:
    int m_0;
};

class SettingsMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SettingsValueA &v56() const { return m_56; }
    const SettingsValueB &v68() const { return m_68; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    SettingsValueA m_56;
    SettingsValueB m_68;
};

class CPSettingsProxy {
public:
    void handleMessage(const SettingsMessage &message) __asm__("FUN_087084a0");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    SettingsValueA m_100;
    SettingsValueB m_112;
};

void CPSettingsProxy::handleMessage(const SettingsMessage &message)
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
                m_100 = message.v56();
                break;
            case 0xc0000001:
                m_112 = message.v68();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
