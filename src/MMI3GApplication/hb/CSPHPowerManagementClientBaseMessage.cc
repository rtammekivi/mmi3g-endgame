/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d88e0");

struct CSPHPowerManagementValue100 {
    int m_0;
};

enum CSPHPowerManagementState {
    cSPHPowerManagementStateMax = 0x7fffffff
};

class CSPHPowerManagementClientBaseBroker {
public:
    int m_0[25];
    CSPHPowerManagementValue100 m_100;
    int m_104;
};

class CSPHPowerManagementClientBase {
public:
    virtual ~CSPHPowerManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0919cc50");
    virtual void vf3(const CSPHPowerManagementValue100 &value1, const CSPHPowerManagementState &state, int value3);
    virtual void vf4(int id);
    virtual void vf5(int id);
    virtual void vf6(int id);

private:
    int m_4[4];
    CSPHPowerManagementClientBaseBroker *m_broker;
    int m_24;
};

void CSPHPowerManagementClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(136, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHPowerManagementState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHPowerManagementState)m_broker->m_104;
            vf3(m_broker->m_100, value, id);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x2:
            vf6(id);
            break;
        case 0x1:
            vf5(id);
            break;
        case 0x0:
            vf4(id);
            break;
        }
        break;
    }
}
