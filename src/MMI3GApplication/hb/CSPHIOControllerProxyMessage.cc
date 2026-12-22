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

class CSPHPersistenceData {
public:
    CSPHPersistenceData &operator=(const CSPHPersistenceData &other) __asm__("FUN_08444368");

private:
    int m_0[4];
};

class IOControllerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CSPHPersistenceData &v56() const { return m_56; }
    const signed char &v72() const { return m_72; }
    const signed char &v73() const { return m_73; }
    const signed char &v74() const { return m_74; }
    const int &v76() const { return m_76; }
    const CSPHPersistenceData &v80() const { return m_80; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CSPHPersistenceData m_56;
    signed char m_72;
    signed char m_73;
    signed char m_74;
    int m_76;
    CSPHPersistenceData m_80;
};

class CSPHIOControllerProxy {
public:
    void handleMessage(const IOControllerMessage &message) __asm__("FUN_091816a4");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CSPHPersistenceData m_100;
    char m_116[24];
    signed char m_140;
    signed char m_141;
    signed char m_142;
    int m_144;
    CSPHPersistenceData m_148;
};

void CSPHIOControllerProxy::handleMessage(const IOControllerMessage &message)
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
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000) {
                m_140 = message.v72();
                m_141 = message.v73();
                m_142 = message.v74();
                m_144 = message.v76();
                m_148 = message.v80();
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
