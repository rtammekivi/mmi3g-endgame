/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0997c648");

struct CSGErrorMemoryAppValue100 {
    int m_0;
};

enum CSGErrorMemoryAppState {
    cSGErrorMemoryAppStateMax = 0x7fffffff
};

class CSGErrorMemoryAppClientBaseBroker {
public:
    int m_0[25];
    CSGErrorMemoryAppValue100 m_100;
    int m_104;
};

class CSGErrorMemoryAppClientBase {
public:
    virtual ~CSGErrorMemoryAppClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09029de4");
    virtual void vf3(const CSGErrorMemoryAppValue100 &value100, const CSGErrorMemoryAppState &state);
    virtual void vf4(int id);
    virtual void vf5(int id);
    virtual void vf6(int id);
    virtual void vf7(int id);
    virtual void vf8(int id);

private:
    int m_4[4];
    CSGErrorMemoryAppClientBaseBroker *m_broker;
    int m_24;
};

void CSGErrorMemoryAppClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(133, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGErrorMemoryAppState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSGErrorMemoryAppState)m_broker->m_104;
            vf3(m_broker->m_100, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x3:
            vf5(id);
            break;
        case 0x1:
            vf4(id);
            break;
        case 0x0:
            vf6(id);
            break;
        case 0x2:
            vf7(id);
            break;
        }
        break;
    }
}
