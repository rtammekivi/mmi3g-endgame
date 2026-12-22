/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d5024");

class CSPHConManClientBaseBroker {
public:
    int m_0[25];
};

class CSPHConManClientBase {
public:
    virtual ~CSPHConManClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09166ec0");
    virtual void vf3(int id);
    virtual void vf4();
    virtual void vf5(int id);

private:
    int m_4[4];
    CSPHConManClientBaseBroker *m_broker;
    int m_24;
};

void CSPHConManClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(123, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    bool handled;
    switch (id) {
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf3(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000000:
            if (id == 0x200) {
                vf4();
                handled = true;
            }
            break;
        }
        if (!handled)
            vf5(code);
        break;
    }
}
