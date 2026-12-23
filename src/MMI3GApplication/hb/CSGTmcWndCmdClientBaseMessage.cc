/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0983bb94");

enum CSGTmcWndCmdState { StateValid = 2 };

static inline bool isValid(const int &state) { return state == StateValid; }

class CSGTmcWndCmdClientBaseBroker {
public:
    int m_0[25];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120[4];
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188[9];
    int m_224;
};

class CSGTmcWndCmdClientBase {
public:
    virtual ~CSGTmcWndCmdClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08d5ee8c");
    virtual void vf3(const int &value, const CSGTmcWndCmdState &state);
    virtual void vf4(const int &value, const CSGTmcWndCmdState &state);
    virtual void vf5(const int &value, const CSGTmcWndCmdState &state);
    virtual void vf6(const int &value, const CSGTmcWndCmdState &state);
    virtual void vf7(const int &value, const CSGTmcWndCmdState &state);
    virtual void vf8(const int &value, const CSGTmcWndCmdState &state);
    virtual void vf9(const int &value, const CSGTmcWndCmdState &state);
    virtual void vf10(const int &value, const CSGTmcWndCmdState &state);
    virtual void vf11(int id);
    virtual void vf12(int id);
    virtual void vf13(int id);
    virtual void vf14(const int &value);
    virtual void vf15(int id);
    virtual void vf16(const int &value);
    virtual void vf17(int id);
    virtual void vf18(int id);
    virtual void vf19(int code);

private:
    int m_4[4];
    CSGTmcWndCmdClientBaseBroker *m_broker;
    int m_24;
};

void CSGTmcWndCmdClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(215, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGTmcWndCmdState state;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            state = (CSGTmcWndCmdState)m_broker->m_148;
            vf3(m_broker->m_100, state);
            break;
        case 0xc0000001:
            state = (CSGTmcWndCmdState)m_broker->m_152;
            vf4(m_broker->m_104, state);
            break;
        case 0xc0000002:
            state = (CSGTmcWndCmdState)m_broker->m_156;
            vf5(m_broker->m_108, state);
            break;
        case 0xc0000003:
            state = (CSGTmcWndCmdState)m_broker->m_160;
            vf6(m_broker->m_112, state);
            break;
        case 0xc0000004:
            state = (CSGTmcWndCmdState)m_broker->m_164;
            vf7(m_broker->m_116, state);
            break;
        case 0xc0000005:
            state = (CSGTmcWndCmdState)m_broker->m_168;
            vf8(m_broker->m_136, state);
            break;
        case 0xc0000006:
            state = (CSGTmcWndCmdState)m_broker->m_172;
            vf9(m_broker->m_140, state);
            break;
        case 0xc0000007:
            state = (CSGTmcWndCmdState)m_broker->m_176;
            vf10(m_broker->m_144, state);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x3:
            vf15(id);
            break;
        case 0x4:
            vf17(id);
            break;
        case 0x1:
            vf12(id);
            break;
        case 0x5:
            vf18(id);
            break;
        case 0x2:
            vf13(id);
            break;
        case 0x0:
            vf11(id);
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
                int firstState = m_broker->m_180;
                const int &first = m_broker->m_188[0];
                valid = valid && isValid(firstState);
                if (valid) {
                    vf14(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_184;
                const int &first = m_broker->m_224;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf16(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf19(code);
        break;
    }
}
