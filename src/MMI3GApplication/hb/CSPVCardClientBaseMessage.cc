/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099db0e4");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPVCardValue112 {
    int m_0;
};

class CSPVCardClientBaseBroker {
public:
    int m_0[25];
    int m_100;
    int m_104;
    int m_108;
    CSPVCardValue112 m_112;
};

class CSPVCardClientBase {
public:
    virtual ~CSPVCardClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091c7b5c");
    virtual void vf3(int value1, const CSPVCardValue112 &value2);
    virtual void vf4(int id);
    virtual void vf5(const CSPVCardValue112 &value1);
    virtual void vf6(int id);

private:
    int m_4[4];
    CSPVCardClientBaseBroker *m_broker;
    int m_24;
};

void CSPVCardClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(129, sourceFile);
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
            vf4(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_104;
                const CSPVCardValue112 &second = m_broker->m_112;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf3(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_104;
                const CSPVCardValue112 &first = m_broker->m_112;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf5(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf6(code);
        break;
    }
}
