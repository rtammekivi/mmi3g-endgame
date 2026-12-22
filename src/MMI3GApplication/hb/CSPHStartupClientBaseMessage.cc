/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d8770");

struct CSPHStartupValue100 {
    int m_0;
};

struct CSPHStartupValue104 {
    int m_0;
};

struct CSPHStartupValue108 {
    int m_0;
};

struct CSPHStartupValue112 {
    int m_0;
};

struct CSPHStartupValue116 {
    int m_0;
};

struct CSPHStartupValue120 {
    int m_0;
};

struct CSPHStartupValue124 {
    int m_0;
};

struct CSPHStartupValue128 {
    int m_0;
};

struct CSPHStartupValue132 {
    int m_0;
};

struct CSPHStartupValue136 {
    int m_0;
};

struct CSPHStartupValue140 {
    int m_0;
};

struct CSPHStartupValue144 {
    int m_0;
};

struct CSPHStartupValue148 {
    int m_0;
};

struct CSPHStartupValue212 {
    int m_0;
};

struct CSPHStartupValue216 {
    int m_0;
};

enum CSPHStartupState {
    cSPHStartupStateMax = 0x7fffffff
};

class CSPHStartupClientBaseBroker {
public:
    int m_0[25];
    CSPHStartupValue100 m_100;
    CSPHStartupValue104 m_104;
    CSPHStartupValue108 m_108;
    CSPHStartupValue112 m_112;
    CSPHStartupValue116 m_116;
    CSPHStartupValue120 m_120;
    CSPHStartupValue124 m_124;
    CSPHStartupValue128 m_128;
    CSPHStartupValue132 m_132;
    CSPHStartupValue136 m_136;
    CSPHStartupValue140 m_140;
    CSPHStartupValue144 m_144;
    CSPHStartupValue148 m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    int m_200;
    int m_204;
    int m_208;
    CSPHStartupValue212 m_212;
    CSPHStartupValue216 m_216;
};

class CSPHStartupClientBase {
public:
    virtual ~CSPHStartupClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0871db6c");
    virtual void vf3(const CSPHStartupValue100 &value100, const CSPHStartupState &state);
    virtual void vf4(const CSPHStartupValue104 &value104, const CSPHStartupState &state);
    virtual void vf5(const CSPHStartupValue108 &value108, const CSPHStartupState &state);
    virtual void vf6(const CSPHStartupValue112 &value112, const CSPHStartupState &state);
    virtual void vf7(const CSPHStartupValue116 &value116, const CSPHStartupState &state);
    virtual void vf8(const CSPHStartupValue120 &value120, const CSPHStartupState &state);
    virtual void vf9(const CSPHStartupValue124 &value124, const CSPHStartupState &state);
    virtual void vf10(const CSPHStartupValue128 &value128, const CSPHStartupState &state);
    virtual void vf11(const CSPHStartupValue132 &value132, const CSPHStartupState &state);
    virtual void vf12(const CSPHStartupValue136 &value136, const CSPHStartupState &state);
    virtual void vf13(const CSPHStartupValue140 &value140, const CSPHStartupState &state);
    virtual void vf14(const CSPHStartupValue144 &value144, const CSPHStartupState &state);
    virtual void vf15(const CSPHStartupValue148 &value148, const CSPHStartupState &state);
    virtual void vf16(int id);
    virtual void vf17(const CSPHStartupValue212 &value212, const CSPHStartupValue216 &value216);
    virtual void vf18(int id);

private:
    int m_4[4];
    CSPHStartupClientBaseBroker *m_broker;
    int m_24;
};

void CSPHStartupClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(214, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHStartupState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc000000b:
            value = (CSPHStartupState)m_broker->m_196;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000000:
            value = (CSPHStartupState)m_broker->m_152;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000001:
            value = (CSPHStartupState)m_broker->m_156;
            vf5(m_broker->m_108, value);
            break;
        case 0xc0000002:
            value = (CSPHStartupState)m_broker->m_160;
            vf6(m_broker->m_112, value);
            break;
        case 0xc0000003:
            value = (CSPHStartupState)m_broker->m_164;
            vf7(m_broker->m_116, value);
            break;
        case 0xc0000004:
            value = (CSPHStartupState)m_broker->m_168;
            vf8(m_broker->m_120, value);
            break;
        case 0xc0000005:
            value = (CSPHStartupState)m_broker->m_172;
            vf9(m_broker->m_124, value);
            break;
        case 0xc0000006:
            value = (CSPHStartupState)m_broker->m_176;
            vf10(m_broker->m_128, value);
            break;
        case 0xc0000007:
            value = (CSPHStartupState)m_broker->m_180;
            vf11(m_broker->m_132, value);
            break;
        case 0xc0000008:
            value = (CSPHStartupState)m_broker->m_184;
            vf12(m_broker->m_136, value);
            break;
        case 0xc0000009:
            value = (CSPHStartupState)m_broker->m_188;
            vf13(m_broker->m_140, value);
            break;
        case 0xc000000a:
            value = (CSPHStartupState)m_broker->m_192;
            vf14(m_broker->m_144, value);
            break;
        case 0xc000000c:
            value = (CSPHStartupState)m_broker->m_200;
            vf15(m_broker->m_148, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf16(id);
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
                int firstState = m_broker->m_204;
                const CSPHStartupValue212 &first = m_broker->m_212;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_208;
                const CSPHStartupValue216 &second = m_broker->m_216;
                valid = valid && secondState == 2;
                if (valid) {
                    vf17(first, second);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf18(code);
        break;
    }
}
