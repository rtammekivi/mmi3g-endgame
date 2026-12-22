/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d2d0c");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPHBtPresCtrlValue100 {
    int m_0;
};

struct CSPHBtPresCtrlValue104 {
    int m_0;
};

struct CSPHBtPresCtrlValue108 {
    int m_0;
};

struct CSPHBtPresCtrlValue168 {
    int m_0;
};

struct CSPHBtPresCtrlValue172 {
    int m_0;
};

struct CSPHBtPresCtrlValue184 {
    int m_0;
};

struct CSPHBtPresCtrlValue188 {
    int m_0;
};

struct CSPHBtPresCtrlValue192 {
    int m_0;
};

enum CSPHBtPresCtrlState {
    cSPHBtPresCtrlStateMax = 0x7fffffff
};

class CSPHBtPresCtrlClientBaseBroker {
public:
    int m_0[25];
    CSPHBtPresCtrlValue100 m_100;
    CSPHBtPresCtrlValue104 m_104;
    CSPHBtPresCtrlValue108 m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    unsigned char m_160;
    int m_164;
    CSPHBtPresCtrlValue168 m_168;
    CSPHBtPresCtrlValue172 m_172;
    int m_176;
    int m_180;
    CSPHBtPresCtrlValue184 m_184;
    CSPHBtPresCtrlValue188 m_188;
    CSPHBtPresCtrlValue192 m_192;
};

class CSPHBtPresCtrlClientBase {
public:
    virtual ~CSPHBtPresCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09138650");
    virtual void vf3(const CSPHBtPresCtrlValue100 &value1, const CSPHBtPresCtrlState &state);
    virtual void vf4(const CSPHBtPresCtrlValue104 &value1, const CSPHBtPresCtrlState &state);
    virtual void vf5(const CSPHBtPresCtrlValue108 &value1, const CSPHBtPresCtrlState &state);
    virtual void vf6(int id);
    virtual void vf7(unsigned char value1);
    virtual void vf8(int id);
    virtual void vf9(unsigned char value1);
    virtual void vf10(int id);
    virtual void vf11(unsigned char value1);
    virtual void vf12(int id);
    virtual void vf13(int id);
    virtual void vf14(int id);
    virtual void vf15(int id);
    virtual void vf16(const CSPHBtPresCtrlValue168 &value1, const CSPHBtPresCtrlValue172 &value2, int value3);
    virtual void vf17(int id);
    virtual void vf18(int id);
    virtual void vf19(int id);
    virtual void vf20(const CSPHBtPresCtrlValue184 &value1, const CSPHBtPresCtrlValue188 &value2);
    virtual void vf21(int id);
    virtual void vf22(int id);
    virtual void vf23(const CSPHBtPresCtrlValue192 &value1);
    virtual void vf24(int id);
    virtual void vf25(int id);

private:
    int m_4[4];
    CSPHBtPresCtrlClientBaseBroker *m_broker;
    int m_24;
};

void CSPHBtPresCtrlClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(246, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHBtPresCtrlState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHBtPresCtrlState)m_broker->m_112;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSPHBtPresCtrlState)m_broker->m_116;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000002:
            value = (CSPHBtPresCtrlState)m_broker->m_120;
            vf5(m_broker->m_108, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf6(id);
            break;
        case 0x8:
            vf21(id);
            break;
        case 0x7:
            vf19(id);
            break;
        case 0xa:
            vf24(id);
            break;
        case 0x9:
            vf22(id);
            break;
        case 0x3:
            vf12(id);
            break;
        case 0x6:
            vf17(id);
            break;
        case 0x1:
            vf8(id);
            break;
        case 0x5:
            vf15(id);
            break;
        case 0x2:
            vf10(id);
            break;
        case 0x4:
            vf14(id);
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
                const unsigned char &first = m_broker->m_160;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf7(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_152;
                const CSPHBtPresCtrlValue184 &first = m_broker->m_184;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_148;
                const CSPHBtPresCtrlValue188 &second = m_broker->m_188;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf20(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_156;
                const CSPHBtPresCtrlValue192 &first = m_broker->m_192;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf23(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const int &first = m_broker->m_164;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf13(first);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_144;
                const int &first = m_broker->m_180;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf18(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const unsigned char &first = m_broker->m_160;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf9(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_132;
                const CSPHBtPresCtrlValue168 &first = m_broker->m_168;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_136;
                const CSPHBtPresCtrlValue172 &second = m_broker->m_172;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_140;
                const int &third = m_broker->m_176;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf16(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const unsigned char &first = m_broker->m_160;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf11(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf25(code);
        break;
    }
}
