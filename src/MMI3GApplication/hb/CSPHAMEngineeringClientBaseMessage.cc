/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d1e9c");

struct CSPHAMEngineeringValue100 {
    int m_0;
};

struct CSPHAMEngineeringValue104 {
    int m_0;
};

struct CSPHAMEngineeringValue108 {
    int m_0;
};

struct CSPHAMEngineeringValue112 {
    int m_0;
};

struct CSPHAMEngineeringValue116 {
    int m_0;
};

struct CSPHAMEngineeringValue120 {
    int m_0;
};

struct CSPHAMEngineeringValue124 {
    int m_0;
};

struct CSPHAMEngineeringValue128 {
    int m_0;
};

struct CSPHAMEngineeringValue132 {
    int m_0;
};

enum CSPHAMEngineeringState {
    cSPHAMEngineeringStateMax = 0x7fffffff
};

class CSPHAMEngineeringClientBaseBroker {
public:
    int m_0[25];
    CSPHAMEngineeringValue100 m_100;
    CSPHAMEngineeringValue104 m_104;
    CSPHAMEngineeringValue108 m_108;
    CSPHAMEngineeringValue112 m_112;
    CSPHAMEngineeringValue116 m_116;
    CSPHAMEngineeringValue120 m_120;
    CSPHAMEngineeringValue124 m_124;
    CSPHAMEngineeringValue128 m_128;
    CSPHAMEngineeringValue132 m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
};

class CSPHAMEngineeringClientBase {
public:
    virtual ~CSPHAMEngineeringClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091286d8");
    virtual void vf3(const CSPHAMEngineeringValue100 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf4(const CSPHAMEngineeringValue104 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf5(const CSPHAMEngineeringValue108 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf6(const CSPHAMEngineeringValue112 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf7(const CSPHAMEngineeringValue116 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf8(const CSPHAMEngineeringValue120 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf9(const CSPHAMEngineeringValue124 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf10(const CSPHAMEngineeringValue128 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf11(const CSPHAMEngineeringValue132 &value1, const CSPHAMEngineeringState &state, int value3);
    virtual void vf12(int id);
    virtual void vf13(int id);
    virtual void vf14(int id);
    virtual void vf15(int id);
    virtual void vf16(int id);

private:
    int m_4[4];
    CSPHAMEngineeringClientBaseBroker *m_broker;
    int m_24;
};

void CSPHAMEngineeringClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(204, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHAMEngineeringState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHAMEngineeringState)m_broker->m_136;
            vf3(m_broker->m_100, value, id);
            break;
        case 0xc0000001:
            value = (CSPHAMEngineeringState)m_broker->m_140;
            vf4(m_broker->m_104, value, id);
            break;
        case 0xc0000002:
            value = (CSPHAMEngineeringState)m_broker->m_144;
            vf5(m_broker->m_108, value, id);
            break;
        case 0xc0000003:
            value = (CSPHAMEngineeringState)m_broker->m_148;
            vf6(m_broker->m_112, value, id);
            break;
        case 0xc0000004:
            value = (CSPHAMEngineeringState)m_broker->m_152;
            vf7(m_broker->m_116, value, id);
            break;
        case 0xc0000005:
            value = (CSPHAMEngineeringState)m_broker->m_156;
            vf8(m_broker->m_120, value, id);
            break;
        case 0xc0000006:
            value = (CSPHAMEngineeringState)m_broker->m_160;
            vf9(m_broker->m_124, value, id);
            break;
        case 0xc0000007:
            value = (CSPHAMEngineeringState)m_broker->m_164;
            vf10(m_broker->m_128, value, id);
            break;
        case 0xc0000008:
            value = (CSPHAMEngineeringState)m_broker->m_168;
            vf11(m_broker->m_132, value, id);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x1:
            vf13(id);
            break;
        case 0x2:
            vf14(id);
            break;
        case 0x3:
            vf15(id);
            break;
        case 0x4:
            vf16(id);
            break;
        case 0x0:
            vf12(id);
            break;
        }
        break;
    }
}
