/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09523a68");

struct CDTCPSetupData {
    int m_0[6];
};

class CSGDTCPSetupBroker {
public:
    int m_0[25];
    int m_state0;
    int m_state1;
    CDTCPSetupData m_data0;
    CDTCPSetupData m_data1;
};

class CSGDTCPSetupClientBase {
public:
    virtual ~CSGDTCPSetupClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0848c798");
    virtual void onRequest0Failed(int id);
    virtual void onResponse2();
    virtual void onData0(const CDTCPSetupData &data);
    virtual void onRequest1Failed(int id);
    virtual void onResponse3();
    virtual void onData1(const CDTCPSetupData &data);
    virtual void onRequest2Failed(int id);
    virtual void onResponse4();
    virtual void onRequest3Failed(int id);
    virtual void onResponse5();
    virtual void onError(int code);

private:
    int m_4[4];
    CSGDTCPSetupBroker *m_broker;
    int m_24;
};

void CSGDTCPSetupClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(171, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    switch (id) {
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 2:
            onRequest2Failed(id);
            break;
        case 3:
            onRequest3Failed(id);
            break;
        case 1:
            onRequest1Failed(id);
            break;
        case 0:
            onRequest0Failed(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int state = m_broker->m_state1;
                const CDTCPSetupData &data = m_broker->m_data1;
                valid = valid && state == 2;
                if (valid) {
                    onData1(data);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int state = m_broker->m_state0;
                const CDTCPSetupData &data = m_broker->m_data0;
                valid = valid && state == 2;
                if (valid) {
                    onData0(data);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                onResponse4();
                handled = true;
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                onResponse5();
                handled = true;
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                onResponse3();
                handled = true;
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                onResponse2();
                handled = true;
            }
            break;
        }
        if (!handled)
            onError(code);
        break;
    }
}
