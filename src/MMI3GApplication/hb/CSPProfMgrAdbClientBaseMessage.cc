/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099dbabc");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPProfMgrAdbValue100 {
    int m_0;
};

struct CSPProfMgrAdbValue104 {
    int m_0;
};

struct CSPProfMgrAdbValue108 {
    int m_0;
};

struct CSPProfMgrAdbValue112 {
    int m_0;
};

struct CSPProfMgrAdbValue116 {
    int m_0;
};

struct CSPProfMgrAdbValue120 {
    int m_0;
};

enum CSPProfMgrAdbState {
    cSPProfMgrAdbStateMax = 0x7fffffff
};

class CSPProfMgrAdbClientBaseBroker {
public:
    int m_0[25];
    CSPProfMgrAdbValue100 m_100;
    CSPProfMgrAdbValue104 m_104;
    CSPProfMgrAdbValue108 m_108;
    CSPProfMgrAdbValue112 m_112;
    CSPProfMgrAdbValue116 m_116;
    CSPProfMgrAdbValue120 m_120;
    int m_124;
    int m_128;
    int m_132;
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
};

class CSPProfMgrAdbClientBase {
public:
    virtual ~CSPProfMgrAdbClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091ced20");
    virtual void vf3(const CSPProfMgrAdbValue100 &value1, const CSPProfMgrAdbState &state);
    virtual void vf4(const CSPProfMgrAdbValue104 &value1, const CSPProfMgrAdbState &state);
    virtual void vf5(const CSPProfMgrAdbValue108 &value1, const CSPProfMgrAdbState &state);
    virtual void vf6(const CSPProfMgrAdbValue112 &value1, const CSPProfMgrAdbState &state);
    virtual void vf7(const CSPProfMgrAdbValue116 &value1, const CSPProfMgrAdbState &state);
    virtual void vf8(const CSPProfMgrAdbValue120 &value1, const CSPProfMgrAdbState &state);
    virtual void vf9();
    virtual void vf10(int value1, int value2, int value3);
    virtual void vf11(int id);
    virtual void vf12(int id);
    virtual void vf13();
    virtual void vf14(int id);
    virtual void vf15();
    virtual void vf16(int id);
    virtual void vf17(int id);
    virtual void vf18(int id);
    virtual void vf19(int id);

private:
    int m_4[4];
    CSPProfMgrAdbClientBaseBroker *m_broker;
    int m_24;
};

void CSPProfMgrAdbClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(213, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPProfMgrAdbState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPProfMgrAdbState)m_broker->m_124;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSPProfMgrAdbState)m_broker->m_128;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000002:
            value = (CSPProfMgrAdbState)m_broker->m_132;
            vf5(m_broker->m_108, value);
            break;
        case 0xc0000003:
            value = (CSPProfMgrAdbState)m_broker->m_136;
            vf6(m_broker->m_112, value);
            break;
        case 0xc0000004:
            value = (CSPProfMgrAdbState)m_broker->m_140;
            vf7(m_broker->m_116, value);
            break;
        case 0xc0000005:
            value = (CSPProfMgrAdbState)m_broker->m_144;
            vf8(m_broker->m_120, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf11(id);
            break;
        case 0x3:
            vf17(id);
            break;
        case 0x1:
            vf14(id);
            break;
        case 0x2:
            vf16(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000003:
            if (id == 0x200) {
                vf13();
                handled = true;
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_160;
                const int &first = m_broker->m_176;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf12(first);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_160;
                const int &first = m_broker->m_176;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf18(first);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                vf9();
                handled = true;
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                vf15();
                handled = true;
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_148;
                const int &first = m_broker->m_164;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_152;
                const int &second = m_broker->m_168;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_156;
                const int &third = m_broker->m_172;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf10(first, second, third);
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
