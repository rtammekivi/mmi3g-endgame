/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0998eb7c");

static inline bool isValid(const int &state) { return state == 2; }

struct CDiagnoseSpeechValue100 {
    int m_0;
};

struct CDiagnoseSpeechValue104 {
    int m_0;
};

struct CDiagnoseSpeechValue108 {
    int m_0;
};

struct CDiagnoseSpeechValue112 {
    int m_0[4];
};

struct CDiagnoseSpeechValue128 {
    int m_0;
};

struct CDiagnoseSpeechValue132 {
    int m_0;
};

struct CDiagnoseSpeechValue136 {
    int m_0;
};

struct CDiagnoseSpeechValue140 {
    int m_0[4];
};

struct CDiagnoseSpeechValue156 {
    int m_0;
};

struct CDiagnoseSpeechValue160 {
    int m_0[4];
};

struct CDiagnoseSpeechValue176 {
    short m_0;
};

struct CDiagnoseSpeechValue178 {
    short m_0;
};

struct CDiagnoseSpeechValue180 {
    int m_0;
};

struct CDiagnoseSpeechValue252 {
    int m_0;
};

struct CDiagnoseSpeechValue256 {
    int m_0;
};

enum CDiagnoseSpeechState {
    cDiagnoseSpeechStateMax = 0x7fffffff
};

class CDiagnoseSpeechClientBaseBroker {
public:
    int m_0[25];
    CDiagnoseSpeechValue100 m_100;
    CDiagnoseSpeechValue104 m_104;
    CDiagnoseSpeechValue108 m_108;
    CDiagnoseSpeechValue112 m_112;
    CDiagnoseSpeechValue128 m_128;
    CDiagnoseSpeechValue132 m_132;
    CDiagnoseSpeechValue136 m_136;
    CDiagnoseSpeechValue140 m_140;
    CDiagnoseSpeechValue156 m_156;
    CDiagnoseSpeechValue160 m_160;
    CDiagnoseSpeechValue176 m_176;
    CDiagnoseSpeechValue178 m_178;
    CDiagnoseSpeechValue180 m_180;
    int m_184;
    int m_188;
    int m_192;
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
    int m_236;
    int m_240;
    int m_244;
    int m_248;
    CDiagnoseSpeechValue252 m_252;
    CDiagnoseSpeechValue256 m_256;
    int m_260;
    unsigned char m_264;
};

class CDiagnoseSpeechClientBase {
public:
    virtual ~CDiagnoseSpeechClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09083430");
    virtual void vf3(const CDiagnoseSpeechValue100 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf4(const CDiagnoseSpeechValue104 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf5(const CDiagnoseSpeechValue108 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf6(const CDiagnoseSpeechValue112 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf7(const CDiagnoseSpeechValue128 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf8(const CDiagnoseSpeechValue132 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf9(const CDiagnoseSpeechValue136 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf10(const CDiagnoseSpeechValue140 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf11(const CDiagnoseSpeechValue156 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf12(const CDiagnoseSpeechValue160 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf13(const CDiagnoseSpeechValue176 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf14(const CDiagnoseSpeechValue178 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf15(const CDiagnoseSpeechValue180 &value1, const CDiagnoseSpeechState &state, int value3);
    virtual void vf16(int id);
    virtual void vf17();
    virtual void vf18(int id);
    virtual void vf19(const CDiagnoseSpeechValue252 &value1);
    virtual void vf20(int id);
    virtual void vf21(const CDiagnoseSpeechValue252 &value1);
    virtual void vf22(int id);
    virtual void vf23(const CDiagnoseSpeechValue252 &value1, const CDiagnoseSpeechValue256 &value2, int value3);
    virtual void vf24(int id);
    virtual void vf25(const CDiagnoseSpeechValue252 &value1);
    virtual void vf26(int id);
    virtual void vf27(const CDiagnoseSpeechValue252 &value1);
    virtual void vf28(int id);
    virtual void vf29(unsigned char value1);
    virtual void vf30(int id);
    virtual void vf31(int id);

private:
    int m_4[4];
    CDiagnoseSpeechClientBaseBroker *m_broker;
    int m_24;
};

void CDiagnoseSpeechClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(292, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CDiagnoseSpeechState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CDiagnoseSpeechState)m_broker->m_184;
            vf3(m_broker->m_100, value, id);
            break;
        case 0xc0000001:
            value = (CDiagnoseSpeechState)m_broker->m_188;
            vf4(m_broker->m_104, value, id);
            break;
        case 0xc0000002:
            value = (CDiagnoseSpeechState)m_broker->m_192;
            vf5(m_broker->m_108, value, id);
            break;
        case 0xc0000003:
            value = (CDiagnoseSpeechState)m_broker->m_196;
            vf6(m_broker->m_112, value, id);
            break;
        case 0xc000000c:
            value = (CDiagnoseSpeechState)m_broker->m_232;
            vf7(m_broker->m_128, value, id);
            break;
        case 0xc0000004:
            value = (CDiagnoseSpeechState)m_broker->m_200;
            vf8(m_broker->m_132, value, id);
            break;
        case 0xc0000005:
            value = (CDiagnoseSpeechState)m_broker->m_204;
            vf9(m_broker->m_136, value, id);
            break;
        case 0xc0000006:
            value = (CDiagnoseSpeechState)m_broker->m_208;
            vf10(m_broker->m_140, value, id);
            break;
        case 0xc0000007:
            value = (CDiagnoseSpeechState)m_broker->m_212;
            vf11(m_broker->m_156, value, id);
            break;
        case 0xc0000008:
            value = (CDiagnoseSpeechState)m_broker->m_216;
            vf12(m_broker->m_160, value, id);
            break;
        case 0xc0000009:
            value = (CDiagnoseSpeechState)m_broker->m_220;
            vf13(m_broker->m_176, value, id);
            break;
        case 0xc000000a:
            value = (CDiagnoseSpeechState)m_broker->m_224;
            vf14(m_broker->m_178, value, id);
            break;
        case 0xc000000b:
            value = (CDiagnoseSpeechState)m_broker->m_228;
            vf15(m_broker->m_180, value, id);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x7:
            vf30(id);
            break;
        case 0x6:
            vf28(id);
            break;
        case 0x0:
            vf16(id);
            break;
        case 0x3:
            vf22(id);
            break;
        case 0x4:
            vf24(id);
            break;
        case 0x1:
            vf18(id);
            break;
        case 0x5:
            vf26(id);
            break;
        case 0x2:
            vf20(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_248;
                const unsigned char &first = m_broker->m_264;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf29(first);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                vf17();
                handled = true;
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_244;
                const CDiagnoseSpeechValue252 &first = m_broker->m_252;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_236;
                const CDiagnoseSpeechValue256 &second = m_broker->m_256;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_240;
                const int &third = m_broker->m_260;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf23(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_244;
                const CDiagnoseSpeechValue252 &first = m_broker->m_252;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf25(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_244;
                const CDiagnoseSpeechValue252 &first = m_broker->m_252;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf19(first);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_244;
                const CDiagnoseSpeechValue252 &first = m_broker->m_252;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf27(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_244;
                const CDiagnoseSpeechValue252 &first = m_broker->m_252;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf21(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf31(code);
        break;
    }
}
