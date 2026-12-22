/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099db7d0");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPProfileManagerValue100 {
    int m_0;
};

struct CSPProfileManagerValue132 {
    int m_0;
};

struct CSPProfileManagerValue152 {
    int m_0;
};

enum CSPProfileManagerState {
    cSPProfileManagerStateMax = 0x7fffffff
};

class CSPProfileManagerClientBaseBroker {
public:
    int m_0[25];
    CSPProfileManagerValue100 m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    CSPProfileManagerValue132 m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    CSPProfileManagerValue152 m_152;
};

class CSPProfileManagerClientBase {
public:
    virtual ~CSPProfileManagerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091cca0c");
    virtual void vf3(const CSPProfileManagerValue100 &value1, const CSPProfileManagerState &state, int value3);
    virtual void vf4(int id);
    virtual void vf5(const CSPProfileManagerValue132 &value1, int value2, int value3, int value4, int value5);
    virtual void vf6(int id);
    virtual void vf7(const CSPProfileManagerValue132 &value1);
    virtual void vf8(int id);
    virtual void vf9(const CSPProfileManagerValue132 &value1);
    virtual void vf10(int id);
    virtual void vf11(const CSPProfileManagerValue132 &value1);
    virtual void vf12(int id);
    virtual void vf13(const CSPProfileManagerValue132 &value1, const CSPProfileManagerValue152 &value2);
    virtual void vf14(int id);

private:
    int m_4[4];
    CSPProfileManagerClientBaseBroker *m_broker;
    int m_24;
};

void CSPProfileManagerClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(178, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPProfileManagerState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPProfileManagerState)m_broker->m_104;
            vf3(m_broker->m_100, value, id);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf4(id);
            break;
        case 0x2:
            vf10(id);
            break;
        case 0x1:
            vf8(id);
            break;
        case 0x3:
            vf6(id);
            break;
        case 0x4:
            vf12(id);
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
                int firstState = m_broker->m_124;
                const CSPProfileManagerValue132 &first = m_broker->m_132;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_108;
                const int &second = m_broker->m_136;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_112;
                const int &third = m_broker->m_140;
                valid = valid && isValid(thirdState);
                int fourthState = m_broker->m_116;
                const int &fourth = m_broker->m_144;
                valid = valid && isValid(fourthState);
                int fifthState = m_broker->m_120;
                const int &fifth = m_broker->m_148;
                valid = valid && isValid(fifthState);
                if (valid) {
                    vf5(first, second, third, fourth, fifth);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const CSPProfileManagerValue132 &first = m_broker->m_132;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf11(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const CSPProfileManagerValue132 &first = m_broker->m_132;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf9(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const CSPProfileManagerValue132 &first = m_broker->m_132;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf7(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const CSPProfileManagerValue132 &first = m_broker->m_132;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_128;
                const CSPProfileManagerValue152 &second = m_broker->m_152;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf13(first, second);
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
