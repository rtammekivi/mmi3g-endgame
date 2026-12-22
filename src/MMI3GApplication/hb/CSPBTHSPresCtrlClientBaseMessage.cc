/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d9e50");

struct CSPBTHSPresCtrlValue100 {
    int m_0;
};

struct CSPBTHSPresCtrlValue104 {
    int m_0;
};

struct CSPBTHSPresCtrlValue108 {
    int m_0;
};

struct CSPBTHSPresCtrlValue112 {
    int m_0;
};

enum CSPBTHSPresCtrlState {
    cSPBTHSPresCtrlStateMax = 0x7fffffff
};

class CSPBTHSPresCtrlClientBaseBroker {
public:
    int m_0[25];
    CSPBTHSPresCtrlValue100 m_100;
    CSPBTHSPresCtrlValue104 m_104;
    CSPBTHSPresCtrlValue108 m_108;
    CSPBTHSPresCtrlValue112 m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
};

class CSPBTHSPresCtrlClientBase {
public:
    virtual ~CSPBTHSPresCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091b53cc");
    virtual void vf3(const CSPBTHSPresCtrlValue100 &value1, const CSPBTHSPresCtrlState &state);
    virtual void vf4(const CSPBTHSPresCtrlValue104 &value1, const CSPBTHSPresCtrlState &state);
    virtual void vf5(const CSPBTHSPresCtrlValue108 &value1, const CSPBTHSPresCtrlState &state);
    virtual void vf6(const CSPBTHSPresCtrlValue112 &value1, const CSPBTHSPresCtrlState &state);

private:
    int m_4[4];
    CSPBTHSPresCtrlClientBaseBroker *m_broker;
    int m_24;
};

void CSPBTHSPresCtrlClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(139, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPBTHSPresCtrlState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPBTHSPresCtrlState)m_broker->m_116;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSPBTHSPresCtrlState)m_broker->m_120;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000002:
            value = (CSPBTHSPresCtrlState)m_broker->m_124;
            vf5(m_broker->m_108, value);
            break;
        case 0xc0000003:
            value = (CSPBTHSPresCtrlState)m_broker->m_128;
            vf6(m_broker->m_112, value);
            break;
        }
        break;
    }
}
