/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d372c");

struct CSPHCallListsValue100 {
    int m_0;
};

struct CSPHCallListsValue104 {
    int m_0[9];
};

struct CSPHCallListsValue140 {
    int m_0[9];
};

struct CSPHCallListsValue176 {
    int m_0[9];
};

struct CSPHCallListsValue212 {
    int m_0[9];
};

struct CSPHCallListsValue248 {
    int m_0[9];
};

struct CSPHCallListsValue284 {
    int m_0[9];
};

struct CSPHCallListsValue320 {
    int m_0;
};

struct CSPHCallListsValue324 {
    int m_0;
};

enum CSPHCallListsState {
    cSPHCallListsStateMax = 0x7fffffff
};

class CSPHCallListsClientBaseBroker {
public:
    int m_0[25];
    CSPHCallListsValue100 m_100;
    CSPHCallListsValue104 m_104;
    CSPHCallListsValue140 m_140;
    CSPHCallListsValue176 m_176;
    CSPHCallListsValue212 m_212;
    CSPHCallListsValue248 m_248;
    CSPHCallListsValue284 m_284;
    CSPHCallListsValue320 m_320;
    CSPHCallListsValue324 m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    int m_344;
    int m_348;
    int m_352;
    int m_356;
    int m_360;
};

class CSPHCallListsClientBase {
public:
    virtual ~CSPHCallListsClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09141b68");
    virtual void vf3(const CSPHCallListsValue100 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf4(const CSPHCallListsValue104 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf5(const CSPHCallListsValue140 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf6(const CSPHCallListsValue176 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf7(const CSPHCallListsValue212 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf8(const CSPHCallListsValue248 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf9(const CSPHCallListsValue284 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf10(const CSPHCallListsValue320 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf11(const CSPHCallListsValue324 &value1, const CSPHCallListsState &state, int value3);
    virtual void vf12(int id);
    virtual void vf13(int id);
    virtual void vf14(int id);
    virtual void vf15(int id);

private:
    int m_4[4];
    CSPHCallListsClientBaseBroker *m_broker;
    int m_24;
};

void CSPHCallListsClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(198, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHCallListsState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHCallListsState)m_broker->m_328;
            vf3(m_broker->m_100, value, id);
            break;
        case 0xc0000001:
            value = (CSPHCallListsState)m_broker->m_332;
            vf4(m_broker->m_104, value, id);
            break;
        case 0xc0000002:
            value = (CSPHCallListsState)m_broker->m_336;
            vf5(m_broker->m_140, value, id);
            break;
        case 0xc0000003:
            value = (CSPHCallListsState)m_broker->m_340;
            vf6(m_broker->m_176, value, id);
            break;
        case 0xc0000004:
            value = (CSPHCallListsState)m_broker->m_344;
            vf7(m_broker->m_212, value, id);
            break;
        case 0xc0000006:
            value = (CSPHCallListsState)m_broker->m_352;
            vf8(m_broker->m_248, value, id);
            break;
        case 0xc0000005:
            value = (CSPHCallListsState)m_broker->m_348;
            vf9(m_broker->m_284, value, id);
            break;
        case 0xc0000007:
            value = (CSPHCallListsState)m_broker->m_356;
            vf10(m_broker->m_320, value, id);
            break;
        case 0xc0000008:
            value = (CSPHCallListsState)m_broker->m_360;
            vf11(m_broker->m_324, value, id);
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
        case 0x0:
            vf12(id);
            break;
        case 0x3:
            vf15(id);
            break;
        }
        break;
    }
}
