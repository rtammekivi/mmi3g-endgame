/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d6c20");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPHIOControllerValue100 {
    int m_0[4];
};

struct CSPHIOControllerValue144 {
    int m_0;
};

struct CSPHIOControllerValue148 {
    int m_0;
};

enum CSPHIOControllerState {
    cSPHIOControllerStateMax = 0x7fffffff
};

class CSPHIOControllerClientBaseBroker {
public:
    int m_0[25];
    CSPHIOControllerValue100 m_100;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    unsigned char m_140;
    unsigned char m_141;
    unsigned char m_142;
    CSPHIOControllerValue144 m_144;
    CSPHIOControllerValue148 m_148;
};

class CSPHIOControllerClientBase {
public:
    virtual ~CSPHIOControllerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09180bc4");
    virtual void vf3(const CSPHIOControllerValue100 &value1, const CSPHIOControllerState &state, int value3);
    virtual void vf4(int id);
    virtual void vf5(unsigned char value1, unsigned char value2, unsigned char value3, const CSPHIOControllerValue144 &value4, const CSPHIOControllerValue148 &value5);
    virtual void vf6(int id);

private:
    int m_4[4];
    CSPHIOControllerClientBaseBroker *m_broker;
    int m_24;
};

void CSPHIOControllerClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(130, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHIOControllerState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHIOControllerState)m_broker->m_116;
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
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_120;
                const unsigned char &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_124;
                const unsigned char &second = m_broker->m_141;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_128;
                const unsigned char &third = m_broker->m_142;
                valid = valid && isValid(thirdState);
                int fourthState = m_broker->m_136;
                const CSPHIOControllerValue144 &fourth = m_broker->m_144;
                valid = valid && isValid(fourthState);
                int fifthState = m_broker->m_132;
                const CSPHIOControllerValue148 &fifth = m_broker->m_148;
                valid = valid && isValid(fifthState);
                if (valid) {
                    vf5(first, second, third, fourth, fifth);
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
