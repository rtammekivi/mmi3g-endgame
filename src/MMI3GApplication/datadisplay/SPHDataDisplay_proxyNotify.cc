/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &v) __asm__("FUN_0806d09c");
    short major;
    short minor;
    short patch;
};

class CDDVisibilities {
public:
    CDDVisibilities &operator=(const CDDVisibilities &v) __asm__("FUN_09171140");
    int m_visibility;
    int m_command;
};

class CDDAttributeList {
public:
    CDDAttributeList &operator=(const CDDAttributeList &l) __asm__("FUN_09170fb0");
    char m_0[32];
};

class CDDNotification {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &txBufferFreeElements() const { return m_txBufferFreeElements; }

    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    int m_powerState;
    CDDAttributeList m_frames;
    char m_distanceBar;
    char m_93;
    char m_pad94[2];
    CDDVisibilities m_stateLine;
    CDDVisibilities m_list;
    CDDVisibilities m_rgi;
    int m_txBufferFreeElements;
};

class CDDProxyBaseP6 {
public:
    void setAttributeState(unsigned int id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned int id, unsigned int id2, unsigned int type, int seq) __asm__("FUN_08093a20");

    void *m_vptr;
    char m_pad4[32];
    CInterfaceVersion m_version;
    char m_pad42[100 - 42];
};

class CSPHDataDisplayProxy : public CDDProxyBaseP6 {
public:
    void handleMessage(const CDDNotification &m) __asm__("FUN_09172720");

    int m_powerState;
    CDDAttributeList m_frames;
    char m_distanceBar;
    char m_89;
    char m_pad8a[2];
    CDDVisibilities m_stateLine;
    CDDVisibilities m_list;
    CDDVisibilities m_rgi;
    int m_attrs[7];
    int m_events[1];
    int m_txBufferFreeElements;
};

void CSPHDataDisplayProxy::handleMessage(const CDDNotification &m)
{
    unsigned int type = m.m_type;
    unsigned int id = m.m_id;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = m.interfaceVersion();
                break;
            case 0xc0000000:
                m_powerState = m.m_powerState;
                break;
            case 0xc0000001:
                m_frames = m.m_frames;
                break;
            case 0xc0000002:
                m_distanceBar = m.m_distanceBar;
                break;
            case 0xc0000006:
                m_89 = m.m_93;
                break;
            case 0xc0000003:
                m_stateLine = m.m_stateLine;
                break;
            case 0xc0000004:
                m_list = m.m_list;
                break;
            case 0xc0000005:
                m_rgi = m.m_rgi;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000)
                m_txBufferFreeElements = m.txBufferFreeElements();
        }
        break;
    }
    dispatch(id, id, type, m.m_seq);
}
