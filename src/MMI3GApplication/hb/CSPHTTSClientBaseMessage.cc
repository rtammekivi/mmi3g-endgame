/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d9e7c");

struct CSPHTTSValue100 {
    int m_0[2];
};

struct CSPHTTSValue108 {
    int m_0;
};

struct CSPHTTSValue112 {
    int m_0;
};

struct CSPHTTSValue116 {
    int m_0;
};

struct CSPHTTSValue120 {
    int m_0;
};

struct CSPHTTSValue124 {
    int m_0;
};

struct CSPHTTSValue128 {
    int m_0[4];
};

struct CSPHTTSValue144 {
    int m_0[4];
};

struct CSPHTTSValue160 {
    int m_0;
};

struct CSPHTTSValue164 {
    int m_0;
};

struct CSPHTTSValue168 {
    int m_0;
};

struct CSPHTTSValue172 {
    int m_0;
};

struct CSPHTTSValue176 {
    int m_0;
};

struct CSPHTTSValue180 {
    int m_0;
};

struct CSPHTTSValue248 {
    int m_0;
};

enum CSPHTTSState {
    cSPHTTSStateMax = 0x7fffffff
};

class CSPHTTSClientBaseBroker {
public:
    int m_0[25];
    CSPHTTSValue100 m_100;
    CSPHTTSValue108 m_108;
    CSPHTTSValue112 m_112;
    CSPHTTSValue116 m_116;
    CSPHTTSValue120 m_120;
    CSPHTTSValue124 m_124;
    CSPHTTSValue128 m_128;
    CSPHTTSValue144 m_144;
    CSPHTTSValue160 m_160;
    CSPHTTSValue164 m_164;
    CSPHTTSValue168 m_168;
    CSPHTTSValue172 m_172;
    CSPHTTSValue176 m_176;
    CSPHTTSValue180 m_180;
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
    CSPHTTSValue248 m_248;
    unsigned char m_252;
};

class CSPHTTSClientBase {
public:
    virtual ~CSPHTTSClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08737718");
    virtual void vf3(const CSPHTTSValue100 &value100, const CSPHTTSState &state);
    virtual void vf4(const CSPHTTSValue108 &value108, const CSPHTTSState &state);
    virtual void vf5(const CSPHTTSValue112 &value112, const CSPHTTSState &state);
    virtual void vf6(const CSPHTTSValue116 &value116, const CSPHTTSState &state);
    virtual void vf7(const CSPHTTSValue120 &value120, const CSPHTTSState &state);
    virtual void vf8(const CSPHTTSValue124 &value124, const CSPHTTSState &state);
    virtual void vf9(const CSPHTTSValue128 &value128, const CSPHTTSState &state);
    virtual void vf10(const CSPHTTSValue144 &value144, const CSPHTTSState &state);
    virtual void vf11(const CSPHTTSValue160 &value160, const CSPHTTSState &state);
    virtual void vf12(const CSPHTTSValue164 &value164, const CSPHTTSState &state);
    virtual void vf13(const CSPHTTSValue168 &value168, const CSPHTTSState &state);
    virtual void vf14(const CSPHTTSValue172 &value172, const CSPHTTSState &state);
    virtual void vf15(const CSPHTTSValue176 &value176, const CSPHTTSState &state);
    virtual void vf16(const CSPHTTSValue180 &value180, const CSPHTTSState &state);
    virtual void vf17(int id);
    virtual void vf18(const CSPHTTSValue248 &value248);
    virtual void vf19(int id);
    virtual void vf20(unsigned char value252, const CSPHTTSValue248 &value248);
    virtual void vf21(int id);
    virtual void vf22(const CSPHTTSValue248 &value248);
    virtual void vf23(int id);
    virtual void vf24(const CSPHTTSValue248 &value248);
    virtual void vf25(int id);
    virtual void vf26(const CSPHTTSValue248 &value248);
    virtual void vf27(int id);
    virtual void vf28(const CSPHTTSValue248 &value248);
    virtual void vf29(int id);
    virtual void vf30(const CSPHTTSValue248 &value248);
    virtual void vf31(int id);

private:
    int m_4[4];
    CSPHTTSClientBaseBroker *m_broker;
    int m_24;
};

void CSPHTTSClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(293, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHTTSState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc000000d:
            value = (CSPHTTSState)m_broker->m_236;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSPHTTSState)m_broker->m_188;
            vf4(m_broker->m_108, value);
            break;
        case 0xc0000000:
            value = (CSPHTTSState)m_broker->m_184;
            vf5(m_broker->m_112, value);
            break;
        case 0xc0000004:
            value = (CSPHTTSState)m_broker->m_200;
            vf6(m_broker->m_116, value);
            break;
        case 0xc0000003:
            value = (CSPHTTSState)m_broker->m_196;
            vf7(m_broker->m_120, value);
            break;
        case 0xc0000002:
            value = (CSPHTTSState)m_broker->m_192;
            vf8(m_broker->m_124, value);
            break;
        case 0xc0000005:
            value = (CSPHTTSState)m_broker->m_204;
            vf9(m_broker->m_128, value);
            break;
        case 0xc0000006:
            value = (CSPHTTSState)m_broker->m_208;
            vf10(m_broker->m_144, value);
            break;
        case 0xc0000007:
            value = (CSPHTTSState)m_broker->m_212;
            vf11(m_broker->m_160, value);
            break;
        case 0xc0000008:
            value = (CSPHTTSState)m_broker->m_216;
            vf12(m_broker->m_164, value);
            break;
        case 0xc0000009:
            value = (CSPHTTSState)m_broker->m_220;
            vf13(m_broker->m_168, value);
            break;
        case 0xc000000a:
            value = (CSPHTTSState)m_broker->m_224;
            vf14(m_broker->m_172, value);
            break;
        case 0xc000000b:
            value = (CSPHTTSState)m_broker->m_228;
            vf15(m_broker->m_176, value);
            break;
        case 0xc000000c:
            value = (CSPHTTSState)m_broker->m_232;
            vf16(m_broker->m_180, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf19(id);
            break;
        case 0x1:
            vf21(id);
            break;
        case 0x5:
            vf29(id);
            break;
        case 0x6:
            vf17(id);
            break;
        case 0x2:
            vf27(id);
            break;
        case 0x4:
            vf23(id);
            break;
        case 0x3:
            vf25(id);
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
                int firstState = m_broker->m_244;
                const unsigned char &first = m_broker->m_252;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_240;
                const CSPHTTSValue248 &second = m_broker->m_248;
                valid = valid && secondState == 2;
                if (valid) {
                    vf20(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_240;
                const CSPHTTSValue248 &first = m_broker->m_248;
                valid = valid && firstState == 2;
                if (valid) {
                    vf22(first);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_240;
                const CSPHTTSValue248 &first = m_broker->m_248;
                valid = valid && firstState == 2;
                if (valid) {
                    vf30(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_240;
                const CSPHTTSValue248 &first = m_broker->m_248;
                valid = valid && firstState == 2;
                if (valid) {
                    vf18(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_240;
                const CSPHTTSValue248 &first = m_broker->m_248;
                valid = valid && firstState == 2;
                if (valid) {
                    vf28(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_240;
                const CSPHTTSValue248 &first = m_broker->m_248;
                valid = valid && firstState == 2;
                if (valid) {
                    vf24(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_240;
                const CSPHTTSValue248 &first = m_broker->m_248;
                valid = valid && firstState == 2;
                if (valid) {
                    vf26(first);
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
