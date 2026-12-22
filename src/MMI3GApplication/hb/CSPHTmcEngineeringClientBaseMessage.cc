/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0998be18");

static inline bool isValid(const int &state) { return state == 2; }

class CSPHTmcEngineeringClientBaseBroker {
public:
    int m_0[25];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
};

class CSPHTmcEngineeringClientBase {
public:
    virtual ~CSPHTmcEngineeringClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0906cf98");
    virtual void vf3(int id);
    virtual void vf4(int id);
    virtual void vf5(int id);
    virtual void vf6(int id);
    virtual void vf7(int id);
    virtual void vf8(int id);

private:
    int m_4[4];
    CSPHTmcEngineeringClientBaseBroker *m_broker;
    int m_24;
};

void CSPHTmcEngineeringClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(141, sourceFile);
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
        case 0x2:
            vf6(id);
            break;
        case 0x0:
            vf3(id);
            break;
        case 0x1:
            vf4(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_112;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf7(first);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_104;
                const int &first = m_broker->m_108;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf5(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf8(code);
        break;
    }
}
