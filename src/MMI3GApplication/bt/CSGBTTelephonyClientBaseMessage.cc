/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099522e8");

enum CSGBTTelephonyState {
    BTTelephonyStateMax = 0x7fffffff
};

struct CBTTelephonyValue100 {
    int m_0;
};

struct CBTTelephonyValue104 {
    int m_0;
};

struct CBTTelephonyValue108 {
    int m_0;
};

struct CBTTelephonyPairs {
    int m_0[4];
};

class CSGBTTelephonyBroker {
public:
    int m_0[25];
    CBTTelephonyValue100 m_100;
    CBTTelephonyValue104 m_104;
    CBTTelephonyValue108 m_108;
    CBTTelephonyPairs m_pairs;
    int m_states[4];
};

class CSGBTTelephonyClientBase {
public:
    virtual ~CSGBTTelephonyClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fb7670");
    virtual void onValue100(const CBTTelephonyValue100 &value, const CSGBTTelephonyState &state);
    virtual void onValue104(const CBTTelephonyValue104 &value, const CSGBTTelephonyState &state);
    virtual void onValue108(const CBTTelephonyValue108 &value, const CSGBTTelephonyState &state);
    virtual void onPairs(const CBTTelephonyPairs &pairs, const CSGBTTelephonyState &state);

private:
    int m_4[4];
    CSGBTTelephonyBroker *m_broker;
    int m_24;
};

void CSGBTTelephonyClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(139, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGBTTelephonyState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSGBTTelephonyState)m_broker->m_states[0];
            onValue100(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSGBTTelephonyState)m_broker->m_states[1];
            onValue104(m_broker->m_104, value);
            break;
        case 0xc0000003:
            value = (CSGBTTelephonyState)m_broker->m_states[3];
            onValue108(m_broker->m_108, value);
            break;
        case 0xc0000002:
            value = (CSGBTTelephonyState)m_broker->m_states[2];
            onPairs(m_broker->m_pairs, value);
            break;
        }
        break;
    }
}
