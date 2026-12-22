/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099525b8");

struct CVersionInfoData {
    int m_0;
};

class CSGVersionInfoBroker {
public:
    int m_0[25];
    int m_state;
    CVersionInfoData m_versionInfo;
};

class CSGVersionInfoClientBase {
public:
    virtual ~CSGVersionInfoClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fb9660");
    virtual void onVersionInfo(const CVersionInfoData &versionInfo);
    virtual void onRequestFailed(int id);
    virtual void onError(int code);

private:
    int m_4[4];
    CSGVersionInfoBroker *m_broker;
    int m_24;
};

void CSGVersionInfoClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(123, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    switch (id) {
    case 0x204:
    case 0x205:
        switch (code) {
        case 0:
            onRequestFailed(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int state = m_broker->m_state;
                const CVersionInfoData &versionInfo = m_broker->m_versionInfo;
                valid = valid && state == 2;
                if (valid) {
                    onVersionInfo(versionInfo);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            onError(code);
        break;
    }
}
