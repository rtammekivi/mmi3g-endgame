/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099db4ec");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPPhonebookDownloadCtrlValue100 {
    int m_0;
};

struct CSPPhonebookDownloadCtrlValue104 {
    int m_0;
};

struct CSPPhonebookDownloadCtrlValue132 {
    int m_0;
};

struct CSPPhonebookDownloadCtrlValue140 {
    int m_0;
};

enum CSPPhonebookDownloadCtrlState {
    cSPPhonebookDownloadCtrlStateMax = 0x7fffffff
};

class CSPPhonebookDownloadCtrlClientBaseBroker {
public:
    int m_0[25];
    CSPPhonebookDownloadCtrlValue100 m_100;
    CSPPhonebookDownloadCtrlValue104 m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    CSPPhonebookDownloadCtrlValue132 m_132;
    int m_136;
    CSPPhonebookDownloadCtrlValue140 m_140;
    int m_144;
};

class CSPPhonebookDownloadCtrlClientBase {
public:
    virtual ~CSPPhonebookDownloadCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091caa0c");
    virtual void vf3(const CSPPhonebookDownloadCtrlValue100 &value1, const CSPPhonebookDownloadCtrlState &state, int value3);
    virtual void vf4(const CSPPhonebookDownloadCtrlValue104 &value1, const CSPPhonebookDownloadCtrlState &state, int value3);
    virtual void vf5(int id);
    virtual void vf6(const CSPPhonebookDownloadCtrlValue132 &value1);
    virtual void vf7(int id);
    virtual void vf8(const CSPPhonebookDownloadCtrlValue132 &value1);
    virtual void vf9(int id);
    virtual void vf10(const CSPPhonebookDownloadCtrlValue140 &value1, int value2);
    virtual void vf11(int id);
    virtual void vf12(const CSPPhonebookDownloadCtrlValue140 &value1, const CSPPhonebookDownloadCtrlValue132 &value2);
    virtual void vf13(int id);
    virtual void vf14(int id);

private:
    int m_4[4];
    CSPPhonebookDownloadCtrlClientBaseBroker *m_broker;
    int m_24;
};

void CSPPhonebookDownloadCtrlClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(179, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPPhonebookDownloadCtrlState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPPhonebookDownloadCtrlState)m_broker->m_108;
            vf3(m_broker->m_100, value, id);
            break;
        case 0xc0000001:
            value = (CSPPhonebookDownloadCtrlState)m_broker->m_112;
            vf4(m_broker->m_104, value, id);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x2:
            vf11(id);
            break;
        case 0x3:
            vf13(id);
            break;
        case 0x1:
            vf5(id);
            break;
        case 0x0:
            vf7(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const CSPPhonebookDownloadCtrlValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_128;
                const CSPPhonebookDownloadCtrlValue132 &second = m_broker->m_132;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf12(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const CSPPhonebookDownloadCtrlValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_120;
                const int &second = m_broker->m_144;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf10(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSPPhonebookDownloadCtrlValue132 &first = m_broker->m_132;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf6(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSPPhonebookDownloadCtrlValue132 &first = m_broker->m_132;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf8(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_116;
                const int &first = m_broker->m_136;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf9(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf14(code);
        break;
    }
}
