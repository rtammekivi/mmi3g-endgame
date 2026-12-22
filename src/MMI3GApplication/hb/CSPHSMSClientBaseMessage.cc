/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d9480");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPHSMSValue100 {
    int m_0;
};

struct CSPHSMSValue104 {
    int m_0[3];
};

struct CSPHSMSValue116 {
    int m_0[5];
};

struct CSPHSMSValue136 {
    int m_0[12];
};

struct CSPHSMSValue184 {
    int m_0;
};

struct CSPHSMSValue188 {
    int m_0;
};

struct CSPHSMSValue192 {
    int m_0;
};

struct CSPHSMSValue236 {
    int m_0;
};

struct CSPHSMSValue240 {
    int m_0[9];
};

struct CSPHSMSValue276 {
    int m_0;
};

enum CSPHSMSState {
    cSPHSMSStateMax = 0x7fffffff
};

class CSPHSMSClientBaseBroker {
public:
    int m_0[25];
    CSPHSMSValue100 m_100;
    CSPHSMSValue104 m_104;
    CSPHSMSValue116 m_116;
    CSPHSMSValue136 m_136;
    CSPHSMSValue184 m_184;
    CSPHSMSValue188 m_188;
    CSPHSMSValue192 m_192;
    int m_196;
    int m_200;
    int m_204;
    int m_208;
    int m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    int m_232;
    CSPHSMSValue236 m_236;
    CSPHSMSValue240 m_240;
    CSPHSMSValue276 m_276;
};

class CSPHSMSClientBase {
public:
    virtual ~CSPHSMSClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091a6724");
    virtual void vf3(const CSPHSMSValue100 &value1, const CSPHSMSState &state, int value3);
    virtual void vf4(const CSPHSMSValue104 &value1, const CSPHSMSState &state, int value3);
    virtual void vf5(const CSPHSMSValue116 &value1, const CSPHSMSState &state, int value3);
    virtual void vf6(const CSPHSMSValue136 &value1, const CSPHSMSState &state, int value3);
    virtual void vf7(const CSPHSMSValue184 &value1, const CSPHSMSState &state, int value3);
    virtual void vf8(const CSPHSMSValue188 &value1, const CSPHSMSState &state, int value3);
    virtual void vf9(const CSPHSMSValue192 &value1, const CSPHSMSState &state, int value3);
    virtual void vf10(int id);
    virtual void vf11(const CSPHSMSValue236 &value1, const CSPHSMSValue240 &value2);
    virtual void vf12(int id);
    virtual void vf13(const CSPHSMSValue236 &value1);
    virtual void vf14(int id);
    virtual void vf15(const CSPHSMSValue236 &value1);
    virtual void vf16(int id);
    virtual void vf17(const CSPHSMSValue236 &value1);
    virtual void vf18(int id);
    virtual void vf19(const CSPHSMSValue236 &value1);
    virtual void vf20(int id);
    virtual void vf21(const CSPHSMSValue236 &value1);
    virtual void vf22(int id);
    virtual void vf23(const CSPHSMSValue236 &value1);
    virtual void vf24(int id);
    virtual void vf25(const CSPHSMSValue236 &value1);
    virtual void vf26(int id);
    virtual void vf27(const CSPHSMSValue236 &value1);
    virtual void vf28(int id);
    virtual void vf29(const CSPHSMSValue236 &value1);
    virtual void vf30(int id);
    virtual void vf31(const CSPHSMSValue236 &value1, const CSPHSMSValue276 &value2);
    virtual void vf32(int id);

private:
    int m_4[4];
    CSPHSMSClientBaseBroker *m_broker;
    int m_24;
};

void CSPHSMSClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(292, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHSMSState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHSMSState)m_broker->m_196;
            vf3(m_broker->m_100, value, id);
            break;
        case 0xc0000001:
            value = (CSPHSMSState)m_broker->m_200;
            vf4(m_broker->m_104, value, id);
            break;
        case 0xc0000002:
            value = (CSPHSMSState)m_broker->m_204;
            vf5(m_broker->m_116, value, id);
            break;
        case 0xc0000003:
            value = (CSPHSMSState)m_broker->m_208;
            vf6(m_broker->m_136, value, id);
            break;
        case 0xc0000004:
            value = (CSPHSMSState)m_broker->m_212;
            vf7(m_broker->m_184, value, id);
            break;
        case 0xc0000005:
            value = (CSPHSMSState)m_broker->m_216;
            vf8(m_broker->m_188, value, id);
            break;
        case 0xc0000006:
            value = (CSPHSMSState)m_broker->m_220;
            vf9(m_broker->m_192, value, id);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x5:
            vf20(id);
            break;
        case 0x4:
            vf18(id);
            break;
        case 0x0:
            vf10(id);
            break;
        case 0xa:
            vf30(id);
            break;
        case 0x2:
            vf14(id);
            break;
        case 0x6:
            vf22(id);
            break;
        case 0x8:
            vf26(id);
            break;
        case 0x1:
            vf12(id);
            break;
        case 0x9:
            vf28(id);
            break;
        case 0x7:
            vf24(id);
            break;
        case 0x3:
            vf16(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf21(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf19(first);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_224;
                const CSPHSMSValue240 &second = m_broker->m_240;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf11(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_232;
                const CSPHSMSValue276 &second = m_broker->m_276;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf31(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf15(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf23(first);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf27(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf13(first);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf29(first);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf25(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_228;
                const CSPHSMSValue236 &first = m_broker->m_236;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf17(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf32(code);
        break;
    }
}
