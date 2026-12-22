/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095e53a4");

struct CSPHOnOffValue100 {
    int m_0[4];
};

struct CSPHOnOffValue116 {
    int m_0[4];
};

struct CSPHOnOffValue132 {
    int m_0;
};

struct CSPHOnOffValue136 {
    int m_0[4];
};

struct CSPHOnOffValue152 {
    int m_0[4];
};

struct CSPHOnOffValue168 {
    int m_0;
};

struct CSPHOnOffValue172 {
    int m_0;
};

enum CSPHOnOffState {
    cSPHOnOffStateMax = 0x7fffffff
};

class CSPHOnOffClientBaseBroker {
public:
    int m_0[25];
    CSPHOnOffValue100 m_100;
    CSPHOnOffValue116 m_116;
    CSPHOnOffValue132 m_132;
    CSPHOnOffValue136 m_136;
    CSPHOnOffValue152 m_152;
    CSPHOnOffValue168 m_168;
    CSPHOnOffValue172 m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    int m_200;
};

class CSPHOnOffClientBase {
public:
    virtual ~CSPHOnOffClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08768650");
    virtual void vf3(const CSPHOnOffValue100 &value100, const CSPHOnOffState &state);
    virtual void vf4(const CSPHOnOffValue116 &value116, const CSPHOnOffState &state);
    virtual void vf5(const CSPHOnOffValue132 &value132, const CSPHOnOffState &state);
    virtual void vf6(const CSPHOnOffValue136 &value136, const CSPHOnOffState &state);
    virtual void vf7(const CSPHOnOffValue152 &value152, const CSPHOnOffState &state);
    virtual void vf8(const CSPHOnOffValue168 &value168, const CSPHOnOffState &state);
    virtual void vf9(const CSPHOnOffValue172 &value172, const CSPHOnOffState &state);
    virtual void vf10(int id);
    virtual void vf11(int id);
    virtual void vf12(int id);
    virtual void vf13(int id);
    virtual void vf14(int id);
    virtual void vf15(int id);

private:
    int m_4[4];
    CSPHOnOffClientBaseBroker *m_broker;
    int m_24;
};

void CSPHOnOffClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(196, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHOnOffState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000001:
            value = (CSPHOnOffState)m_broker->m_180;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000000:
            value = (CSPHOnOffState)m_broker->m_176;
            vf4(m_broker->m_116, value);
            break;
        case 0xc0000002:
            value = (CSPHOnOffState)m_broker->m_184;
            vf5(m_broker->m_132, value);
            break;
        case 0xc0000003:
            value = (CSPHOnOffState)m_broker->m_188;
            vf6(m_broker->m_136, value);
            break;
        case 0xc0000004:
            value = (CSPHOnOffState)m_broker->m_192;
            vf7(m_broker->m_152, value);
            break;
        case 0xc0000005:
            value = (CSPHOnOffState)m_broker->m_196;
            vf8(m_broker->m_168, value);
            break;
        case 0xc0000006:
            value = (CSPHOnOffState)m_broker->m_200;
            vf9(m_broker->m_172, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x2:
            vf12(id);
            break;
        case 0x5:
            vf13(id);
            break;
        case 0x1:
            vf11(id);
            break;
        case 0x3:
            vf14(id);
            break;
        case 0x4:
            vf15(id);
            break;
        case 0x0:
            vf10(id);
            break;
        }
        break;
    }
}
