/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0998eeb0");

static inline bool isValid(const int &state) { return state == 2; }

struct CDiagnoseSpeechServiceValue136 {
    int m_0;
};

struct CDiagnoseSpeechServiceValue140 {
    int m_0;
};

struct CDiagnoseSpeechServiceValue148 {
    int m_0[4];
};

struct CDiagnoseSpeechServiceValue168 {
    int m_0;
};

struct CDiagnoseSpeechServiceValue176 {
    int m_0[4];
};

struct CDiagnoseSpeechServiceValue192 {
    int m_0;
};

class CDiagnoseSpeechServiceClientBaseBroker {
public:
    int m_0[25];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    CDiagnoseSpeechServiceValue136 m_136;
    CDiagnoseSpeechServiceValue140 m_140;
    int m_144;
    CDiagnoseSpeechServiceValue148 m_148;
    unsigned char m_164;
    CDiagnoseSpeechServiceValue168 m_168;
    int m_172;
    CDiagnoseSpeechServiceValue176 m_176;
    CDiagnoseSpeechServiceValue192 m_192;
};

class CDiagnoseSpeechServiceClientBase {
public:
    virtual ~CDiagnoseSpeechServiceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09086b1c");
    virtual void vf3(int id);
    virtual void vf4(const CDiagnoseSpeechServiceValue136 &value1);
    virtual void vf5(int id);
    virtual void vf6(const CDiagnoseSpeechServiceValue136 &value1);
    virtual void vf7(int id);
    virtual void vf8(const CDiagnoseSpeechServiceValue136 &value1, const CDiagnoseSpeechServiceValue140 &value2, int value3);
    virtual void vf9(int id);
    virtual void vf10(const CDiagnoseSpeechServiceValue148 &value1, unsigned char value2);
    virtual void vf11(int id);
    virtual void vf12(const CDiagnoseSpeechServiceValue168 &value1);
    virtual void vf13(int id);
    virtual void vf14(int id);
    virtual void vf15(int id);
    virtual void vf16(const CDiagnoseSpeechServiceValue176 &value1, unsigned char value2);
    virtual void vf17(int id);
    virtual void vf18(const CDiagnoseSpeechServiceValue192 &value1);
    virtual void vf19(int id);

private:
    int m_4[4];
    CDiagnoseSpeechServiceClientBaseBroker *m_broker;
    int m_24;
};

void CDiagnoseSpeechServiceClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(207, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    bool handled;
    switch (id) {
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x5:
            vf13(id);
            break;
        case 0x4:
            vf11(id);
            break;
        case 0x3:
            vf9(id);
            break;
        case 0x7:
            vf17(id);
            break;
        case 0x6:
            vf15(id);
            break;
        case 0x2:
            vf7(id);
            break;
        case 0x0:
            vf3(id);
            break;
        case 0x1:
            vf5(id);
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
                int firstState = m_broker->m_120;
                const int &first = m_broker->m_172;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf14(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_116;
                const CDiagnoseSpeechServiceValue168 &first = m_broker->m_168;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf12(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_112;
                const CDiagnoseSpeechServiceValue148 &first = m_broker->m_148;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_132;
                const unsigned char &second = m_broker->m_164;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf10(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CDiagnoseSpeechServiceValue192 &first = m_broker->m_192;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf18(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const CDiagnoseSpeechServiceValue176 &first = m_broker->m_176;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_132;
                const unsigned char &second = m_broker->m_164;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf16(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const CDiagnoseSpeechServiceValue136 &first = m_broker->m_136;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_104;
                const CDiagnoseSpeechServiceValue140 &second = m_broker->m_140;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_108;
                const int &third = m_broker->m_144;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf8(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const CDiagnoseSpeechServiceValue136 &first = m_broker->m_136;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf4(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const CDiagnoseSpeechServiceValue136 &first = m_broker->m_136;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf6(first);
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
