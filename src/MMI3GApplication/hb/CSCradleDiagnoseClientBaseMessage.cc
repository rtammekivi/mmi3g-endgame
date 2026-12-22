/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d8590");

struct CSCradleDiagnoseValue100 {
    int m_0;
};

struct CSCradleDiagnoseValue104 {
    int m_0;
};

struct CSCradleDiagnoseValue108 {
    int m_0;
};

struct CSCradleDiagnoseValue112 {
    int m_0;
};

struct CSCradleDiagnoseValue116 {
    int m_0[5];
};

enum CSCradleDiagnoseState {
    cSCradleDiagnoseStateMax = 0x7fffffff
};

class CSCradleDiagnoseClientBaseBroker {
public:
    int m_0[25];
    CSCradleDiagnoseValue100 m_100;
    CSCradleDiagnoseValue104 m_104;
    CSCradleDiagnoseValue108 m_108;
    CSCradleDiagnoseValue112 m_112;
    CSCradleDiagnoseValue116 m_116;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
};

class CSCradleDiagnoseClientBase {
public:
    virtual ~CSCradleDiagnoseClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09199b34");
    virtual void vf3(const CSCradleDiagnoseValue100 &value1, const CSCradleDiagnoseState &state, int value3);
    virtual void vf4(const CSCradleDiagnoseValue104 &value1, const CSCradleDiagnoseState &state, int value3);
    virtual void vf5(const CSCradleDiagnoseValue108 &value1, const CSCradleDiagnoseState &state, int value3);
    virtual void vf6(const CSCradleDiagnoseValue112 &value1, const CSCradleDiagnoseState &state, int value3);
    virtual void vf7(const CSCradleDiagnoseValue116 &value1, const CSCradleDiagnoseState &state, int value3);
    virtual void vf8(int id);
    virtual void vf9(int id);
    virtual void vf10(int id);
    virtual void vf11(int id);

private:
    int m_4[4];
    CSCradleDiagnoseClientBaseBroker *m_broker;
    int m_24;
};

void CSCradleDiagnoseClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(170, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSCradleDiagnoseState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSCradleDiagnoseState)m_broker->m_136;
            vf3(m_broker->m_100, value, id);
            break;
        case 0xc0000001:
            value = (CSCradleDiagnoseState)m_broker->m_140;
            vf4(m_broker->m_104, value, id);
            break;
        case 0xc0000002:
            value = (CSCradleDiagnoseState)m_broker->m_144;
            vf5(m_broker->m_108, value, id);
            break;
        case 0xc0000003:
            value = (CSCradleDiagnoseState)m_broker->m_148;
            vf6(m_broker->m_112, value, id);
            break;
        case 0xc0000004:
            value = (CSCradleDiagnoseState)m_broker->m_152;
            vf7(m_broker->m_116, value, id);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x1:
            vf9(id);
            break;
        case 0x0:
            vf8(id);
            break;
        case 0x3:
            vf11(id);
            break;
        case 0x2:
            vf10(id);
            break;
        }
        break;
    }
}
